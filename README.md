<p align="center">
  <a href="https://ko-fi.com/moalawi">
    <img src="https://img.shields.io/badge/Support%20me%20on%20Ko--fi-f57873?style=for-the-badge&logo=ko-fi&logoColor=white" alt="Support me on Ko-fi">
  </a>
</p>

# TimeSplitters decompilation

A matching decompilation of *TimeSplitters* for the PlayStation 2.

> **This repository contains no game content.** You must supply a legally acquired disc dump.

<p align="center">
  <a href="https://github.com/MoAttic/DutyFree2000">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="docs/dutyfree2000-restoration-card-dark.png">
      <source media="(prefers-color-scheme: light)" srcset="docs/dutyfree2000-restoration-card-light.png">
      <img src="docs/dutyfree2000-restoration-card-light.png" width="340" alt="Restoration: See the restoration project at MoAttic/DutyFree2000">
    </picture>
  </a>
</p>

## Progress

<!-- progress -->
<pre><code>all     [████▒▒░░░░░░░░░░░░░░]  20.51% (~34.69%)  1,612,022 of 7,859,454 bytes</code><br><code>us-2.0  [████▒▒▒░░░░░░░░░░░░░]  20.76% (~35.06%)  541,104 of 2,606,981 bytes</code><br><code>us-1.1  [████▒▒▒░░░░░░░░░░░░░]  20.84% (~35.35%)  529,054 of 2,538,278 bytes</code><br><code>eu      [███▒▒▒░░░░░░░░░░░░░░]  19.96% (~33.71%)  541,864 of 2,714,195 bytes</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/slus-20090/"><img src="docs/overview-us-2.0.svg" width="720"></a>

us-2.0 (SLUS-20090, North America). NTSC release, v2.00. SHA256 `19f3adca55a338d75ec7acbf56a808ec1a3e62eb567971867a7d38e1e39938c2`
<pre><code>code      [██████████▒▒▒▒▒▒▒▒░░]  52.57% (~90.66%)  514,600 of 978,924</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.36%  26,504 of 789,700</code><br><code>functions [████████████████▒▒▒░]  81.19% (~99.44%)  2,167 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,273</code></pre>

us-1.1 (SLUS-20090, North America). NTSC release, v1.10. SHA256 `68f6497d79d9aa6e03843d6d2cd79925fa59d038a8a831f92772b50c2f966aa8`
<pre><code>code      [██████████▒▒▒▒▒▒▒▒░░]  52.42% (~90.90%)  501,484 of 956,756</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   3.61%  27,570 of 764,504</code><br><code>functions [████████████████▒▒▒░]  81.13% (~99.47%)  2,124 of 2,618</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 816,934</code></pre>

eu (SLES-50078, Europe). PAL release (EnFrDeEsIt), v1.00. SHA256 `4f7733232ce5ce2d69a4892180b2879cb48fd0e10b48c2d78063168b354493eb`
<pre><code>code      [██████████▒▒▒▒▒▒▒▒░░]  52.61% (~90.67%)  515,440 of 979,820</code><br><code>data      [░░░░░░░░░░░░░░░░░░░░]   2.95%  26,424 of 895,924</code><br><code>functions [████████████████▒▒▒░]  81.19% (~99.44%)  2,167 of 2,669</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 838,367</code></pre>
<!-- /progress -->

## Development & Contributions

Contributions and corrections are welcome. Run `make check` before opening a pull request.

For detailed instructions please see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [CakeUnbakeFramework](https://github.com/MoAttic/CakeUnbakeFramework) with its PlayStation 2 plugin, for every phase from the dig to the guardrails
- [GCC 2.9 ee-991111](https://github.com/decompme/compilers)
- [GNU binutils](https://www.gnu.org/software/binutils/)
<!-- /dependencies -->
