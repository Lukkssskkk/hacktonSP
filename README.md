# Base Subterrânea — HacktonSP

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![Qt](https://img.shields.io/badge/Qt-Widgets-41CD52?logo=qt)
![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake)

## Sobre o projeto

O projeto propõe uma representação virtual de uma base subterrânea em um cenário fictício de crise solar. Seu objetivo é explorar, de maneira interativa, a organização de instalações, a interdependência entre recursos e os desafios do planejamento de um ambiente autossuficiente.

A proposta reúne programação, modelagem tridimensional e apresentação conceitual em três componentes complementares:

| Componente | Descrição |
| --- | --- |
| Simulador em C++/Qt | Interface gráfica para planejar instalações e simular produção, consumo e estoques de recursos. |
| Modelo 3D em STL | Representação tridimensional do bunker, destinada à visualização da proposta estrutural. |
| [README.pdf](README.pdf) | Apresentação do projeto, de sua proposta e de seus conceitos. |

O modelo STL e a apresentação PDF são componentes previstos para o repositório; o link estará disponível quando o PDF for adicionado.

## Funcionalidades do simulador

- Criação, movimentação, edição e remoção de instalações em um mapa interativo.
- Gerenciamento de energia, água, matéria orgânica, minhocas, tenébrios, peixes, hortaliças e fungos.
- Configuração de taxas de produção e consumo por instalação.
- Conexões direcionadas identificadas por recurso.
- Consulta de balanços globais e configuração de estoques.
- Simulação diária com redução da produção quando faltam recursos.
- Ampliação e redução do mapa.
- Personalização de cores, bordas, dimensões e imagem de fundo em `design.h`.

## Tecnologias

- C++17
- Qt Widgets (Qt 6 recomendado; o CMake também prevê Qt 5)
- QGraphicsView, QGraphicsScene e QGraphicsItem
- Qt Designer
- CMake 3.16 ou superior
- Ninja (opcional)
- STL para o modelo tridimensional

## Instalação e compilação

As instruções abaixo são para compilar a partir do código-fonte. Não é necessário instalar um visualizador STL para executar o simulador.

Clone o repositório:

```bash
git clone https://github.com/Lukkssskkk/hacktonSP.git
cd hacktonSP
```

Execute os comandos de compilação na pasta que contém o `CMakeLists.txt`. Caso o simulador esteja em uma subpasta, entre nela primeiro.

### Linux

Instale as dependências de acordo com sua distribuição.

**Arch Linux:**

```bash
sudo pacman -S --needed git gcc cmake ninja qt6-base
```

**Ubuntu / Debian (versões com Qt 6):**

```bash
sudo apt update
sudo apt install git build-essential cmake ninja-build qt6-base-dev
```

**Fedora:**

```bash
sudo dnf install git gcc-c++ cmake ninja-build qt6-qtbase-devel
```

Compile e execute:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
./build/BaseSubterranea
```

### Windows

1. Instale o [Qt Online Installer](https://www.qt.io/download-qt-installer).
2. Selecione Qt 6 para Desktop com MinGW de 64 bits, o compilador MinGW correspondente, Qt Creator, CMake e Ninja.
3. Abra o `CMakeLists.txt` no Qt Creator.
4. Selecione o kit Desktop Qt 6 MinGW de 64 bits.
5. Configure o projeto e pressione `Ctrl+R` para compilar e executar.

Alternativamente, em um terminal PowerShell com o MinGW, CMake e Ninja disponíveis no PATH, configure o caminho do Qt instalado:

```powershell
$qt = 'C:/Qt/6.x.x/mingw_64' # Substitua 6.x.x pela versão instalada
cmake -S . -B build -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
& "$qt/bin/windeployqt.exe" build/BaseSubterranea.exe
.\build\BaseSubterranea.exe
```

Use o compilador compatível com a versão do Qt escolhida. O `windeployqt` copia as bibliotecas Qt necessárias para a pasta do executável; uma distribuição independente pode exigir dependências adicionais do compilador.

### macOS

Instale as ferramentas de linha de comando da Apple:

```bash
xcode-select --install
```

Com o [Homebrew](https://brew.sh/) instalado:

```bash
brew install git cmake ninja qt
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="$(brew --prefix qt)" -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
./build/BaseSubterranea
```

Também é possível utilizar o Qt Creator com um kit Desktop Qt 6 compatível com a arquitetura do Mac (Apple Silicon ou Intel). O CMake atual gera um executável, não um pacote `.app`.

## Utilização

1. Adicione instalações pelos menus Energia, Água, Animais e Plantação.
2. Arraste os blocos para organizar o mapa.
3. Dê um duplo clique em um bloco para editar seu nome e suas taxas de produção e consumo.
4. Utilize **Conexões > Ligação** e selecione a origem e o destino para criar uma conexão compatível.
5. Consulte **Balanço geral** para verificar a diferença entre produção e consumo planejados.
6. Em **Simulação**, configure os estoques iniciais e selecione **Avançar um dia** para acompanhar a evolução dos recursos.

Os valores de produção e consumo começam em zero e devem ser configurados pelo usuário. As conexões representam relações entre instalações; a simulação atual utiliza estoques globais, sem calcular o transporte individual pelas ligações.

## Modelo 3D e apresentação

O arquivo STL poderá ser aberto em programas como [FreeCAD](https://www.freecad.org/) ou [Blender](https://www.blender.org/). O `README.pdf` poderá ser consultado diretamente pelo GitHub após sua inclusão no repositório. Esses arquivos são independentes da compilação do simulador.

## Organização sugerida do repositório

```text
hacktonSP/
├── README.md
├── README.pdf                  # Apresentação (prevista)
├── modelo3d/
│   └── bunker.stl              # Nome sugerido para o modelo
├── CMakeLists.txt
├── main.cpp
├── mainwindow.cpp
├── mainwindow.h
├── mainwindow.ui
├── design.h
├── resources.qrc
├── assets/
│   └── background.png
├── graphics/
│   ├── mindmapnode.cpp
│   ├── mindmapnode.h
│   ├── connection.cpp
│   └── connection.h
├── resources/
│   ├── resource.h
│   └── installation.h
└── simulation/
    ├── simulation.cpp
    └── simulation.h
```

## Desenvolvimento futuro

- [ ] Salvamento e carregamento de projetos em JSON.
- [ ] Simulação de fluxos individuais por conexão.
- [ ] Gerenciamento de habitantes e suas necessidades.
- [ ] Limites de capacidade dos estoques.
- [ ] Gráficos históricos de produção e consumo.
- [ ] Testes automatizados e validação multiplataforma.

## Limitações

Este é um protótipo educacional e conceitual. Os parâmetros são configuráveis e não constituem um modelo biológico ou de engenharia validado. A simulação disponibiliza a produção no dia seguinte e prioriza instalações pela ordem de criação. O projeto não deve ser utilizado como especificação de construção ou garantia de segurança de um abrigo real.

As instruções de compilação foram elaboradas a partir da configuração CMake do projeto; a execução em Linux, Windows e macOS ainda precisa ser validada.
