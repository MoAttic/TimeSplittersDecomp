# TimeSplitters decompilation

A matching decompilation of *TimeSplitters* for the PlayStation 2.

> **This repository contains no game content.** You must supply a legally acquired disc dump.

## Progress

<!-- progress -->
<pre><code>all     [██░░░░░░░░░░░░░░░░░░]  10.92%  858,045 of 7,859,454 bytes</code><br><code>us-2.0  [██░░░░░░░░░░░░░░░░░░]  11.03%  287,425 of 2,606,981 bytes</code><br><code>us-1.1  [██░░░░░░░░░░░░░░░░░░]  11.15%  283,143 of 2,538,278 bytes</code><br><code>eu      [██░░░░░░░░░░░░░░░░░░]  10.59%  287,477 of 2,714,195 bytes</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/slus-20090/"><img src="docs/overview-us-2.0.svg" width="720"></a>

| us-2.0 (SLUS-20090, North America). NTSC release, v2.00. SHA256 `19f3adca55a338d75ec7acbf56a808ec1a3e62eb567971867a7d38e1e39938c2` |
|---|
| <pre><code>code      [█████░░░░░░░░░░░░░░░]  26.71%  261,436 of 978,924</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.29%  25,989 of 789,700</code><br><code>functions [████████████░░░░░░░░]  63.51%  1,695 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,273</code></pre> |

| us-1.1 (SLUS-20090, North America). NTSC release, v1.10. SHA256 `68f6497d79d9aa6e03843d6d2cd79925fa59d038a8a831f92772b50c2f966aa8` |
|---|
| <pre><code>code      [█████░░░░░░░░░░░░░░░]  26.75%  255,904 of 956,756</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.56%  27,239 of 764,504</code><br><code>functions [████████████░░░░░░░░]  64.21%  1,681 of 2,618</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 816,934</code></pre> |

| eu (SLES-50078, Europe). PAL release (EnFrDeEsIt), v1.00. SHA256 `4f7733232ce5ce2d69a4892180b2879cb48fd0e10b48c2d78063168b354493eb` |
|---|
| <pre><code>code      [█████░░░░░░░░░░░░░░░]  26.69%  261,488 of 979,820</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   2.90%  25,989 of 895,924</code><br><code>functions [████████████░░░░░░░░]  63.47%  1,694 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,367</code></pre> |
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
