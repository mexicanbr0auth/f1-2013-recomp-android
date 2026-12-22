# xexgen — mapped_guest.bin gerado do XEX no app (v196)

O usuário não precisa mais do `mapped_guest.bin` antigo: o app gera a imagem
guest mapeada a partir do `default.xex` selecionado.

## Como funciona
- `src/xexgen.cpp`: reimplementação bounds-checked do caminho
  `Xex2LoadImage` do XenonRecomp (MIT, hedge-dev — usado como especificação
  do formato XEX2). XEX inválido retorna erro nomeado em PT, sem crash.
  - Headers/optional headers, security info (imageSize/loadAddress/aesKey).
  - Decrypt AES-128-CBC (chave retail pública do formato → chave de sessão),
    via tiny-AES-c (Unlicense, `thirdparty/tiny-aes/`).
  - Descompressão: none / basic (blocos data+zero) / normal (LZX com
    digest SHA-1 por bloco conferido + chunks remontados).
  - Patch de thunks de import idêntico ao XenonRecomp, incluindo os dois
    detalhes que o cross-check pegou: thunk de função vira
    `nop,nop,nop,blr` em bytes BE (`60 00 00 00`×3 + `4E 80 00 20`) e a
    1ª word de todo thunk (mesmo variável) é byte-swapada.
  - Valida PE mapeado (MZ/PE/tabela de seções dentro da imagem) antes de
    entregar. Critério de seções (rodada 5, bug v195 no aparelho): NÃO
    exige VA+VirtualSize <= imageSize, igual ao XenonRecomp original. No
    título real a .reloc descartável (RVA 0x1400200, VirtualSize 0x12c2d4)
    estoura o image_size 0x14b0000 em 0x7c4d4 — o security info já exclui
    a cauda dela da imagem mapeada, e foi assim que o mapped histórico
    nasceu. A tabela de seções aqui é só metadado: nenhum caminho lê/
    escreve usando VA/VirtualSize (patch de thunks tem bounds próprios
    contra o tamanho da imagem), então seção não-código passando do fim
    (.reloc/BSS) é aceita sem risco. Rejeita, com números no erro
    (índice/nome/VA/vsize/chars/image_size p/ diagnóstico num print):
    seção absurda (VA ou VirtualSize além do teto de sanidade de 512 MiB,
    ou soma estourando 32 bits) e seção de código (IMAGE_SCN_CNT_CODE)
    começando fora da imagem (imagem/título errado de verdade).
- `src/f1_lzx.cpp` + `thirdparty/libmspack/` (LGPL-2.1): LZX em
  `libf1lzx.so` separada, linkada dinamicamente pelo `libf1host.so`
  (cumprimento LGPL: relinkável + texto da licença em
  `assets/licenses/` do APK). Glue seguindo o `xex_patcher.cpp` do
  XenonRecomp (MIT).
- JNI `MainActivity.nativePrepareMappedImage` (integration/host): lê o XEX,
  gera, valida título esperado (base `0x82000000`, tamanho `21692416`),
  grava `.tmp`+rename. Java cacheia por SHA-256 do XEX
  (`mapped_guest.meta`): XEX igual não regera.

## Evidência
- `tests/run-tests.sh`: fixtures sintéticas XEX2 nas 6 combinações
  (none/basic/LZX × sem AES/com AES) geram bytes == esperado; inválidos
  (magic, truncado, digest LZX) rejeitados com erro nomeado. PASS.
- Rodada 5: fixture `reloc_overflow` (+basic/LZX) reproduz o bug da v195
  (3ª seção .reloc RVA 0x7a00 VirtualSize 0xe00, imagem 0x8000, estoura
  0x800): antes da correção rejeitava com o mesmo erro do print
  ("seção PE estoura a imagem"); depois gera ok, bytes == esperado.
  Inválidos novos `code_outside`/`absurd_section` rejeitados com números.
  Cross-check `verify_mapped_guest` (host x86-64 da rodada 4, em /tmp)
  nas 3 fixtures reloc_overflow: `mismatch_bytes=0`.
- Cross-check com o gerador original: `verify_mapped_guest` do backup
  (XenonRecomp `Image::ParseImage`) sobre as mesmas fixtures →
  `mismatch_bytes=0` nas 6. Ou seja: saída byte-idêntica à que produziu o
  `mapped_guest.bin` histórico (21.692.416 B, SHA `9a2a6e7e…528669`).
- Fixture LZX usa bloco uncompressed construído à mão (bits MSB-first em
  words LE); o caminho verbatim/aligned do libmspack é o mesmo código que
  o XenonRecomp usa no título real.
