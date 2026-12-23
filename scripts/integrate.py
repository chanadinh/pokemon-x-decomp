#!/usr/bin/env python3
"""Wire verified milestones into the build, the sweep and the shared docs.

  python3 scripts/integrate.py battle_low_8 battle_mid_6="Summary for the table" ...

For each named milestone directory (already checked with scripts/gate.sh):
  - reconstructed/Makefile and scripts/sweep.sh get its build and verifier lines;
  - README.md: the progress table, the at-a-glance figures, the "So roughly" line, the
    milestone count, the address-band group count and the full milestone list;
  - ROADMAP.md, docs/ANALYSIS_WORKSPACE.md, docs/PLAYABLE_SLICE.md,
    reconstructed/README.md and docs/REA_MCP.md: counts and links.
The table summary defaults to the milestone README's title; give `dir="text"` to set
it. The previous milestone is taken from the end of reconstructed/Makefile. Prints
the new figures. Nothing is committed.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
import progress  # noqa: E402

ONES = 'zero one two three four five six seven eight nine ten eleven twelve thirteen fourteen fifteen sixteen ' \
       'seventeen eighteen nineteen'.split()
TENS = 'zero ten twenty thirty forty fifty sixty seventy eighty ninety'.split()
ORD = {'one': 'first', 'two': 'second', 'three': 'third', 'five': 'fifth', 'eight': 'eighth', 'nine': 'ninth',
       'twelve': 'twelfth'}


def words(n):
    if n < 20:
        return ONES[n]
    if n < 100:
        return TENS[n // 10] + ('' if n % 10 == 0 else '-' + ONES[n % 10])
    head = ONES[n // 100] + ' hundred'
    return head if n % 100 == 0 else head + ' and ' + words(n % 100)


def ordinal(n):
    w = words(n)
    m = re.match(r'(.*?)([a-z]+)$', w)
    pre, last = m.groups()
    if last in ORD:
        last = ORD[last]
    elif last.endswith('y'):
        last = last[:-1] + 'ieth'
    else:
        last += 'th'
    out = (pre + last).replace(' ', '-')
    return out[4:] if out.startswith('one-hundred') else out  # house style: "hundred-and-twentieth"


def cap(s):
    return s[0].upper() + s[1:]


def edit(path, pairs):
    p = ROOT / path
    s = p.read_text(encoding='utf-8')
    for step in pairs:
        if callable(step):
            s = step(s)
            continue
        old, new = step
        if old not in s:
            raise SystemExit(f'{path}: cannot find {old[:80]!r}')
        s = s.replace(old, new, 1)
    p.write_bytes(s.encode('utf-8'))


def title(d):
    first = (ROOT / 'reconstructed' / d / 'README.md').read_text(encoding='utf-8').splitlines()[0]
    return first.lstrip('# ').strip()


def figures(extra):
    out = subprocess.run([sys.executable, str(ROOT / 'scripts/progress.py'), *extra], capture_output=True,
                         text=True, check=True).stdout
    a = re.search(r'all game code: ([\d,]+) functions, ([\d,]+) bytes, ([\d.]+)%', out).groups()
    b = re.search(r'DllBattle: ([\d,]+) functions, ([\d,]+) bytes, ([\d.]+)%', out).groups()
    return a, b


def main():
    new, summary = [], {}
    for arg in sys.argv[1:]:
        name, _, text = arg.partition('=')
        name = Path(name).name
        if not (ROOT / 'reconstructed' / name / 'SHA256SUMS').exists():
            raise SystemExit(f'{name}: not a finished milestone directory')
        new.append(name)
        summary[name] = text or title(name)
    if not new:
        raise SystemExit(__doc__)
    makefile = (ROOT / 'reconstructed/Makefile').read_text()
    listed = re.findall(r'\$\(MAKE\) -C (\S+) \$@', makefile)
    if any(n in listed for n in new):
        raise SystemExit('already integrated: ' + ', '.join(n for n in new if n in listed))
    prev = listed[-1]
    readme = (ROOT / 'README.md').read_text(encoding='utf-8')
    old_count = int(re.search(r'\((\d+) milestones\)', readme).group(1))
    count = old_count + len(new)
    (old_all, old_b) = (re.search(r'\*\*All game code\*\* \(main \+ 133 CRO modules\) \| \*\*([\d,]+) functions, ([\d,]+) bytes\*\* \| \*\*8,782,284 bytes\*\* \| \*\*([\d.]+)%\*\*', readme).groups(),
                        re.search(r'Battle module \(`DllBattle\.cro` text\) \| ([\d,]+) functions, ([\d,]+) bytes \| 840,188 bytes \| ([\d.]+)%', readme).groups())
    (a_fn, a_by, a_pct), (b_fn, b_by, b_pct) = figures(new)

    # build and sweep
    (ROOT / 'reconstructed/Makefile').write_bytes((makefile + ''.join(f'\t$(MAKE) -C {d} $@\n' for d in new)).encode())
    sweep = (ROOT / 'scripts/sweep.sh').read_text()
    anchor = 'python3 -I reconstructed/battle_status/reproduction/check_bindings.py'
    add = ''.join(f"python3 -I reconstructed/{d}/reproduction/verify_rea.py\n"
                  f"python3 -I reconstructed/{d}/reproduction/check_bindings.py | python3 -c \"import json,sys;assert json.load(sys.stdin)=="
                  f"json.load(open('reconstructed/{d}/reproduction/record-comparison.json'));print('{d}-ok')\"\n" for d in new)
    i = sweep.index(anchor)
    (ROOT / 'scripts/sweep.sh').write_bytes((sweep[:i] + add + sweep[i:]).encode())

    w_old, w_new = words(old_count), words(count)
    bands = sum(1 for d in new if re.match(r'battle_(low|mid|core|high)_\d+$', d))

    def readme_counts(s):
        s = s.replace(f'| Battle module (`DllBattle.cro` text) | {old_b[0]} functions, {old_b[1]} bytes | 840,188 bytes | {old_b[2]}% |',
                      f'| Battle module (`DllBattle.cro` text) | {b_fn} functions, {b_by} bytes | 840,188 bytes | {b_pct}% |', 1)
        s = s.replace(f'| **All game code** (main + 133 CRO modules) | **{old_all[0]} functions, {old_all[1]} bytes** | **8,782,284 bytes** | **{old_all[2]}%** |',
                      f'| **All game code** (main + 133 CRO modules) | **{a_fn} functions, {a_by} bytes** | **8,782,284 bytes** | **{a_pct}%** |', 1)
        s = s.replace(f'So roughly **{old_all[2]}%** of the original program has been reconstructed so far\n({old_count} milestones).',
                      f'So roughly **{a_pct}%** of the original program has been reconstructed so far\n({count} milestones).', 1)
        s = s.replace(f'| **{old_all[2]}%** ({old_all[0]} functions) | **{old_b[2]}%** | **{old_count}** |',
                      f'| **{a_pct}%** ({a_fn} functions) | **{b_pct}%** | **{count}** |', 1)
        s = s.replace(f'battle module ({old_b[2]}%)', f'battle module ({b_pct}%)', 1)
        s = s.replace(f'alongside {old_count} connected C', f'alongside {count} connected C', 1)
        s = re.sub(r'(\| Rest of the battle module, by address \| )(\d+)( \|)', lambda m: f'{m[1]}{int(m[2]) + bands}{m[3]}', s, count=1)
        s = re.sub(r'Full milestone list \((\d+)\)', lambda m: f'Full milestone list ({int(m[1]) + len(new)})', s, count=1)
        rows = ''.join(f'| [{title(d)}](reconstructed/{d}/README.md) | {summary[d]} |\n' for d in new)
        end = s.index('\n</details>', s.index('Full milestone list'))
        table_end = s.rindex('|\n', 0, end) + 2
        return s[:table_end] + rows + s[table_end:]
    edit('README.md', [readme_counts])

    links_root = [f'[{d}](reconstructed/{d}/README.md)' for d in new]

    def chain(links):
        return links[0] if len(links) == 1 else ', '.join(links[:-1]) + ' and ' + links[-1]

    edit('ROADMAP.md', [(f'{cap(w_old)} connected host-source milestones now exist', f'{cap(w_new)} connected host-source milestones now exist'),
                        (f'[{prev}](reconstructed/{prev}/README.md).', f'[{prev}](reconstructed/{prev}/README.md), then\n   {chain(links_root)}.')])
    first, last = old_count + 1, count
    span = f'The {ordinal(first)} milestone adds' if first == last else f'The {ordinal(first)} to {ordinal(last)} milestones add'
    para = f"{span} {chain([f'[{title(d).lower()}](../reconstructed/{d}/README.md)' for d in new])}.\n"

    def analysis(s):
        at = s.rindex(f'(../reconstructed/{prev}/README.md)')
        end = s.index('\n\n', at) + 1 if '\n\n' in s[at:] else len(s)
        return s[:end] + '\n' + para + s[end:]
    edit('docs/ANALYSIS_WORKSPACE.md', [analysis])
    edit('docs/PLAYABLE_SLICE.md', [(f'{cap(w_old)} source milestones connect', f'{cap(w_new)} source milestones connect'),
                                    (f'| {cap(w_old)} connected host-source milestones,', f'| {cap(w_new)} connected host-source milestones,'),
                                    lambda s: s.replace(f'(../reconstructed/{prev}/README.md).',
                                                         f'(../reconstructed/{prev}/README.md), then\n'
                                                         + chain([f'[{d}](../reconstructed/{d}/README.md)' for d in new]) + '.', 1)])

    def recon(s):
        s = s.replace(f'contains {w_old} connected', f'contains {w_new} connected', 1)
        bullet = re.search(rf'- `{prev}/`: [^\n]*\n', s)
        s = s[:bullet.end()] + ''.join(f'- `{d}/`: {summary[d][0].lower() + summary[d][1:]}\n' for d in new) + s[bullet.end():]
        return s.replace('are in [', 'are in ' + ''.join(f'[{title(d)}]({d}/README.md),\n' for d in reversed(new)) + '[', 1)
    edit('reconstructed/README.md', [recon])
    rea = (ROOT / 'docs/REA_MCP.md').read_text(encoding='utf-8').rstrip('\n')
    rea += '\n\n' + chain([f'`{d}`' for d in new]) + (' was' if len(new) == 1 else ' were') + \
        ' verified again with `scripts/gate.sh` before being committed.\n'
    (ROOT / 'docs/REA_MCP.md').write_bytes(rea.encode('utf-8'))

    state = ROOT / 'outputs/integrate-state.txt'
    since_full = int(state.read_text().strip() or 0) + 1 if state.exists() else 1
    state.write_text(f'{since_full}\n')
    print(f'integrated {", ".join(new)} (after {prev}); milestones {old_count} -> {count}')
    print(f'all game code: {a_fn} functions, {a_by} bytes, {a_pct}%  |  DllBattle: {b_fn} functions, {b_by} bytes, {b_pct}%')
    print(f'incremental gates since the last full sweep: {since_full}'
          + ('  -> run FULL=1 bash scripts/gate.sh this time' if since_full >= 4 else ''))


if __name__ == '__main__':
    main()
