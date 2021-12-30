// crosscheck.js - runs the census engine inside sepia.html (JavaScript) and src/sepia.c (C) on the
// same varieties and compares every column. Usage: node tools/crosscheck.js [./sepia]. Exit 1 on any mismatch.
'use strict';
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process');
const root = path.join(__dirname, '..'), bin = process.argv[2] || path.join(root, 'sepia');
const html = fs.readFileSync(path.join(root, 'sepia.html'), 'utf8');
const core = html.split('<script id="core">')[1].split('</' + 'script>')[0];
const SEPIA = new Function(core + '\nreturn SEPIA;')();
const cases = [[12, 2], [30, 2], [33, 4], [36, 4], [45, 4], [60, 4], [105, 4], [120, 4], [33, 6], [40, 6],
  [44, 6], [51, 6], [65, 6], [77, 6], [99, 6], [24, 8], [35, 8], [51, 8]];
const st = SEPIA.selftest();
console.log('js selftest\t' + st.ok + '/' + st.total);
let bad = st.ok === st.total ? 0 : 1;
for (const [m, n] of cases) {
  const out = execFileSync(bin, ['census', String(m), String(n)]).toString().trim().split('\n');
  const hd = out[0].split('\t'), row = out[1].split('\t'), r = SEPIA.census(m, n, false);
  const js = [m, n, r.primitive, r.hodge, ...r.chars, r.orbitsAll, ...r.orbits, r.darkNew, r.deep, r.uncovered, r.status].map(String);
  const diff = hd.filter((h, i) => js[i] !== row[i]);
  console.log((diff.length ? 'FAIL' : 'ok') + '\tX_' + m + '^' + n + (diff.length ? '\t' + diff.join(',') : ''));
  if (diff.length) bad = 1;
}
process.exit(bad);
