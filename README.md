# TimeSplitters decompilation

A matching decompilation of *TimeSplitters* for the PlayStation 2.

> **This repository contains no game content.** You must supply a legally acquired disc dump.

## Progress

<!-- progress -->
<pre><code>all     [█░░░░░░░░░░░░░░░░░░░]   9.15%  719,045 of 7,859,454 bytes</code><br><code>us-2.0  [█░░░░░░░░░░░░░░░░░░░]   9.26%  241,293 of 2,606,981 bytes</code><br><code>us-1.1  [█░░░░░░░░░░░░░░░░░░░]   9.30%  236,135 of 2,538,278 bytes</code><br><code>eu      [█░░░░░░░░░░░░░░░░░░░]   8.90%  241,617 of 2,714,195 bytes</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/slus-20090/"><img src="docs/overview-us-2.0.svg" width="720"></a>

| us-2.0 (SLUS-20090, North America). NTSC release, v2.00. SHA256 `19f3adca55a338d75ec7acbf56a808ec1a3e62eb567971867a7d38e1e39938c2` |
|---|
| <pre><code>code      [████░░░░░░░░░░░░░░░░]  22.01%  215,500 of 978,924</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.27%  25,793 of 789,700</code><br><code>functions [████████████░░░░░░░░]  60.81%  1,623 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,273</code></pre> |

| us-1.1 (SLUS-20090, North America). NTSC release, v1.10. SHA256 `68f6497d79d9aa6e03843d6d2cd79925fa59d038a8a831f92772b50c2f966aa8` |
|---|
| <pre><code>code      [████░░░░░░░░░░░░░░░░]  21.85%  209,092 of 956,756</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.54%  27,043 of 764,504</code><br><code>functions [████████████░░░░░░░░]  61.42%  1,608 of 2,618</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 816,934</code></pre> |

| eu (SLES-50078, Europe). PAL release (EnFrDeEsIt), v1.00. SHA256 `4f7733232ce5ce2d69a4892180b2879cb48fd0e10b48c2d78063168b354493eb` |
|---|
| <pre><code>code      [████░░░░░░░░░░░░░░░░]  22.03%  215,824 of 979,820</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   2.88%  25,793 of 895,924</code><br><code>functions [████████████░░░░░░░░]  60.81%  1,623 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,367</code></pre> |
<!-- /progress -->

## Development & Contributions

Contributions and corrections are welcome. Run `make check` before opening a pull request.

For detailed instructions please see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [GCC 2.9 ee-991111](https://github.com/decompme/compilers)
- [GNU binutils](https://www.gnu.org/software/binutils/)
<!-- /dependencies -->
