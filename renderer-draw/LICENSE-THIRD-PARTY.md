# Licenças de terceiros — renderer-draw

Nenhum arquivo de terceiros foi copiado para este diretório. O código é
implementação própria; os **layouts de hardware** (índices/bitfields de
registradores PM4, fetch constants e encoding de microcode Xenos) seguem as
definições públicas do projeto Xenia, usadas como especificação:

- Xenia (https://github.com/xenia-project/xenia) — BSD-3-Clause,
  Copyright (c) 2015, Ben Vanik e contribuidores. Arquivos consultados como
  referência de layout: `src/xenia/gpu/xenos.h`, `registers.h`,
  `register_table.inc`, `ucode.h`, `command_processor.cc`,
  `shader_translator.cc` (leitura apenas; nenhum código transplantado).
  Detile/mips (2026-12-21): endereçamento tiled 2D, layout guest de mips
  e offsets do packed mip tail seguem as definições de hardware em
  `src/xenia/gpu/texture_util.h`/`texture_util.cc`
  (`GetTiledOffset2D`, `GetGuestTextureLayout`, `GetPackedMipLevel`,
  `GetPackedMipOffset`) e os enums de formato/fetch em `xenos.h`, usados
  como especificação; a aritmética de endereçamento foi reimplementada
  em `src/state.cpp` com crédito no cabeçalho da seção.
  Partes do `ucode.h` do Xenia derivam do freedreno (MIT, Rob Clark) —
  idem, só layout de instrução consultado.

Texto BSD-3-Clause (resumo das obrigações): redistribuições em código-fonte
devem manter o aviso de copyright, a lista de condições e o disclaimer;
redistribuições binárias devem reproduzi-los na documentação; o nome do
projeto/contribuidores não pode ser usado como endosso. Ao publicar este
renderer, incluir o aviso acima na documentação do binário por precaução,
mesmo sem código copiado.

SPIR-V/Vulkan são especificações Khronos (uso livre); nenhum header de
terceiros é vendorizado aqui (headers vêm do NDK/SDK do build).
