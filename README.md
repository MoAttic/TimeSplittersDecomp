<p align="center"><a href="https://ko-fi.com/moalawi"><img src="https://img.shields.io/badge/Support%20me%20on%20Ko--fi-f57873?style=for-the-badge&logo=ko-fi&logoColor=white" alt="Support me on Ko-fi"></a></p>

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
<pre><code>all     [███████████████▒▒░░░]  78.96% (~86.28%)  6,205,849 of 7,859,454 bytes</code><br><code>us-2.0  [███████████████▒▒░░░]  78.98% (~86.36%)  2,059,181 of 2,606,981 bytes</code><br><code>us-1.1  [███████████████▒▒░░░]  78.02% (~85.53%)  1,980,521 of 2,538,278 bytes</code><br><code>eu      [███████████████▒▒░░░]  79.80% (~86.89%)  2,166,147 of 2,714,195 bytes</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/slus-20090/#timesplitters-decomp-us-2.0"><img src="docs/Artifacts/overview-us-2.0.svg" width="720"></a>

| us-2.0 (SLUS-20090, North America). NTSC release, v2.00. SHA256 `19f3adca55a338d75ec7acbf56a808ec1a3e62eb567971867a7d38e1e39938c2` |
|---|
| <pre><code>code      [███████████████▒▒▒▒░]  77.71% (~97.35%)  760,732 of 978,924</code><br><code>data      [███████████░░░░░░░░░]  58.26%  460,092 of 789,700</code><br><code>functions [██████████████████▒░]  90.07% (~99.85%)  2,404 of 2,669</code><br><code>blobs     [████████████████████]  100.00%  838,273 of 838,273</code></pre> |

| us-1.1 (SLUS-20090, North America). NTSC release, v1.10. SHA256 `68f6497d79d9aa6e03843d6d2cd79925fa59d038a8a831f92772b50c2f966aa8` |
|---|
| <pre><code>code      [███████████████▒▒▒▒░]  77.42% (~97.35%)  740,732 of 956,756</code><br><code>data      [███████████░░░░░░░░░]  55.30%  422,771 of 764,504</code><br><code>functions [█████████████████▒▒░]  89.95% (~99.84%)  2,355 of 2,618</code><br><code>blobs     [████████████████████]  100.00%  816,934 of 816,934</code></pre> |

| eu (SLES-50078, Europe). PAL release (EnFrDeEsIt), v1.00. SHA256 `4f7733232ce5ce2d69a4892180b2879cb48fd0e10b48c2d78063168b354493eb` |
|---|
| <pre><code>code      [███████████████▒▒▒▒░]  77.72% (~97.36%)  761,608 of 979,820</code><br><code>data      [████████████░░░░░░░░]  63.18%  566,088 of 895,924</code><br><code>functions [██████████████████▒░]  90.07% (~99.85%)  2,404 of 2,669</code><br><code>blobs     [████████████████████]  100.00%  838,367 of 838,367</code></pre> |
<!-- /progress -->

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [CakeUnbake](https://github.com/MoAttic/CakeUnbake)
- [GCC 2.9 ee-991111](https://github.com/decompme/compilers), for the game, newlib, libgcc and most library units
- [GCC 2.9 ee-990721](https://github.com/decompme/compilers), for the Sony library units that `cakeunbake.toml` names
- [GNU binutils](https://www.gnu.org/software/binutils/)
<!-- /dependencies -->
