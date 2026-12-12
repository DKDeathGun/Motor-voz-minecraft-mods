# motor-voz

Motor de reconhecimento de voz por **placa de vídeo** (Vulkan e CUDA) usado pelos meus mods de Minecraft com voz, como o **MakeThemTalk** e o **CareToSay**.

O CurseForge não aceita arquivos `.exe` dentro dos mods. Por isso este pacote fica aqui, e cada mod o baixa só quando o jogador ativa a aceleração por GPU. Antes de executar qualquer arquivo, os mods conferem o SHA-256 de cada um com uma lista que vem dentro do próprio mod.

*English: GPU (Vulkan/CUDA) speech-recognition helper used by my voice-enabled Minecraft mods. Shipped here because CurseForge forbids executables inside mod jars. Mods download it on demand and verify every file's SHA-256 against a list embedded in the mod before running anything.*

## Conteúdo do pacote (`motor-voz-gpu-2.zip`)

| Arquivo | SHA-256 | Origem |
|---|---|---|
| `vulkan/motor-voz.exe` | `9f64140e8d957000601a4edca903413e7a41f05de10cf7340a4c9f4f83c06e8f` | compilado pelo GitHub Actions de `src/motor-voz-vulkan.c` |
| `vulkan/whisper.dll` | `b35d82e2c122e4ecd05821b99e04ac00dac2b23ad40dfe7a26fc3e5195f192a0` | Whisper.net.Runtime.Vulkan 1.8.1 (NuGet) |
| `vulkan/ggml-whisper.dll` | `76c3a0b796ff61fcaa239718d4cd51c995bc36803de727dbbf7c46f4386dab7b` | Whisper.net.Runtime.Vulkan 1.8.1 (NuGet) |
| `vulkan/ggml-base-whisper.dll` | `edb3af5a5afeeb3a2580c43c2c4605e19e8816a5d8065a6daa4d2718dea5e4a2` | Whisper.net.Runtime.Vulkan 1.8.1 (NuGet) |
| `vulkan/ggml-cpu-whisper.dll` | `5db78e672c46f4e688ea94cdf0adc5463a659fd58da31d1e497a861e4c3f079d` | Whisper.net.Runtime.Vulkan 1.8.1 (NuGet) |
| `vulkan/ggml-vulkan-whisper.dll` | `086d61d6007edd0677349fffa460bffa855d9838876e35e8e3d93559c744494f` | Whisper.net.Runtime.Vulkan 1.8.1 (NuGet) |
| `cuda/motor-voz.exe` | `ba55260cb2a2c17972514876fe08ac8e08b7089c05b724747da76021419858e7` | compilado pelo GitHub Actions de `src/motor-voz-cuda.c` |
| `licenses/*` | — | licenças das dependências |

As DLLs do **CUDA** não fazem parte deste pacote. Os mods as baixam do release oficial do whisper.cpp:
`https://github.com/ggml-org/whisper.cpp/releases/download/v1.8.2/whisper-cublas-12.4.0-bin-x64.zip`

> ✔ **Origem das DLLs Vulkan:** as 5 DLLs são idênticas, byte a byte (SHA-256), às de `build/win-x64/` do pacote NuGet oficial [Whisper.net.Runtime.Vulkan 1.8.1](https://www.nuget.org/packages/Whisper.net.Runtime.Vulkan/1.8.1), de Sandro Hanea, licença MIT (verificado em 12/12/2026).

## Como funciona

`motor-voz.exe <modelo.bin>` carrega `whisper.dll` da própria pasta e se comunica pela entrada e saída padrão:

1. Ao carregar o modelo, escreve os 4 bytes `00 43 54 53` (`\0CTS`, herdado do CareToSay).
2. Para cada trecho de áudio recebe: tamanho em bytes (uint32 big-endian, até 192000), 1 byte de idioma (1 = pt, 2 = en, outro = automático) e o áudio PCM 16 bits mono a 16 kHz.
3. Responde com o tamanho do texto (uint16 big-endian) e o texto em UTF-8.

O programa não acessa a rede, não abre outros programas e só importa `KERNEL32.dll`, o runtime C do Windows e as funções `whisper_*` da `whisper.dll`.

## Compilação verificável

O pacote é gerado pelo **GitHub Actions** (`.github/workflows/build.yml`), nos servidores do GitHub, só a partir de fontes públicas:

1. Compila `src/motor-voz-vulkan.c` e `src/motor-voz-cuda.c` com GCC (MSYS2 UCRT64), usando o `whisper.h` oficial do whisper.cpp (Vulkan: commit [`6e7629b`](https://github.com/ggml-org/whisper.cpp/tree/6e7629b14680e6c958fef96cdea602306c0f7433), o mesmo submódulo usado pelo Whisper.net 1.8.1; CUDA: tag v1.8.2). O cabeçalho precisa bater exatamente com as DLLs, porque as structs de parâmetros são passadas por valor.
2. Baixa as DLLs do Vulkan do pacote NuGet oficial Whisper.net.Runtime.Vulkan 1.8.1 e confere o SHA-256 de cada uma.
3. Confere que os executáveis não referenciam funções de rede nem de abrir programas.
4. Publica a Release com o zip, a lista `SHA256SUMS.txt` e uma **atestação de procedência assinada**.

Qualquer pessoa pode confirmar que o zip saiu desse processo:

```
gh attestation verify motor-voz-gpu-2.zip --repo DKDeathGun/Motor-voz-minecraft-mods
```

## Publicar uma versão

1. Envie uma tag `gpu-N` (por exemplo, `gpu-1`). O workflow compila e cria a Release sozinho.
2. Copie os arquivos `vulkan.properties` e `cuda.properties` da Release para os recursos de cada mod. Os executáveis compilados pelo GitHub têm hashes diferentes dos antigos. Para o `cuda.properties`, mantenha as linhas das DLLs do CUDA e troque só a do `motor-voz.exe`.
3. O endereço usado pelos mods é `https://github.com/DKDeathGun/Motor-voz-minecraft-mods/releases/download/gpu-N/motor-voz-gpu-N.zip`.
4. Nunca substitua os arquivos de uma tag já publicada; crie uma tag nova.

Para testar sem publicar, use **Actions → build-gpu-pack → Run workflow**. O zip fica disponível como artefato.
## Licenças

- Código deste repositório: ver `LICENSE`.
- whisper.cpp / ggml: MIT (`licenses/whisper-cpp.txt`).
- Whisper (OpenAI): MIT (`licenses/Whisper.txt`).
- Whisper.net: MIT (`licenses/Whisper.net.txt`).
- whisper-jni (usado pelo motor de CPU dos mods): Apache-2.0 (`licenses/Apache-2.0.txt`).
