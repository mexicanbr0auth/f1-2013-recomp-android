# Licenças de terceiros

Verificado no código/árvore em 2026-12-22. Correção importante:
**XenonRecomp é MIT** (não BSD-3); **Xenia é BSD-3-Clause** e foi usado
como especificação de layout de hardware, sem código copiado.

| Projeto | Licença | Uso aqui | Texto |
|---|---|---|---|
| Xenia (xenia-project) | BSD-3-Clause, © 2015 Ben Vanik e contribuidores | layouts PM4/fetch/microcode/detile consultados como especificação; nenhum arquivo copiado. Partes do `ucode.h` derivam do freedreno (MIT, Rob Clark) — idem, só layout | `Xenia-BSD-3-Clause.txt` |
| XenonRecomp (hedge-dev) | MIT, © 2025 hedge-dev e contribuidores | ferramenta/especificação do formato XEX2 e da recompilação; xexgen é reimplementação bounds-checked | `XenonRecomp-MIT.txt` |
| libmspack | LGPL-2.1 | descompressão LZX em biblioteca separada, link dinâmico (relinkável); fonte de terceiro vendorizada na árvore de dev | `libmspack-LGPL-2.1.txt` |
| tiny-AES-c | Unlicense (domínio público) | AES-128-CBC do XEX2, vendorizado | `tiny-AES-c-Unlicense.txt` |
| SIMDe | MIT, © 2017 Evan Nemerson | headers de intrínsecos usados pelas TUs geradas (árvore de dev) | `SIMDe-MIT.txt` |
| Vulkan-Headers (Khronos) | Apache-2.0 (SPDX nos headers) | headers Vulkan vendorizados na árvore de dev; SPIR-V/Vulkan são especificações Khronos | aviso abaixo |

Aviso Vulkan-Headers: Copyright 2015-2024 The Khronos Group Inc.,
SPDX-License-Identifier: Apache-2.0, conforme cabeçalho dos próprios
arquivos. Se os headers entrarem no repositório, incluir o texto
completo da Apache-2.0 junto.

Não usados no caminho atual (só avaliados em plano): ReXGlue (BSD-3),
XenosRecomp (MIT), FFmpeg (LGPL) — nenhum código deles está no projeto;
citados apenas para não confundir crédito.

## Código original

Licença ainda **não escolhida** pelo mantenedor. Este diretório cobre
só terceiros; não concede licença sobre o código/documentação original.
