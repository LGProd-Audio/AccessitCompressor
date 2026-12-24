# Accessit Compressor v1.0.0

[![License: GPL v3](https://shields.io)](https://gnu.org)
[![Platform: macOS & Windows](https://shields.io)](#)
[![Formats: VST3 | AU | Standalone](https://shields.io)](#)

---

## 🇫🇷 Français

**Accessit Compressor** est une émulation open-source (sous licence **GNU GPLv3**) du compresseur analogique britannique **Bandive Accessit Compressor** de la fin des années 1970 (1979).

### Caractéristiques principales
* **Modélisation physique du circuit (1979)** :
  * Redresseur à diodes silicium **1N4148** (équation exponentielle de Shockley générant un *Soft Knee* progressif naturel).
  * Double enveloppe capacitive (mémoire tantale rapide + lente) pilotant un transistor **JFET** (type 2N5457 / BF245) en région ohmique (~6:1, 2e harmonique chaude).
  * Étage de sortie **TL071 / µA741** alimenté sous +24 V simple rail avec limitation douce de vitesse de balayage (*Slew Rate*) et saturation asymétrique.
  * Micro-dispersion analogique gauche/droite (±2 % de tolérance sur les composants).
* **Qualité DSP Studio** :
  * Suréchantillonnage **4x** polyphasé IIR sans aliasing.
  * Commutation **IN / BYPASS** alignée en phase au sample près (ligne à retard Lagrange) avec fondu anti-clic.
  * Sélecteur **SC 85Hz** : filtre passe-haut sidechain commutable (`85 Hz` pour un mixage moderne propre, ou `OFF` pour retrouver la réponse pleine bande d'époque).
* **Ergonomie & Design** :
  * Façade fidèle à l'unité matérielle d'origine avec vumètre analogique *Dynamic Range Reduction* (-20 à +3 dB).
  * Fenêtre vectorielle redimensionnable proportionnellement, double-clic de réinitialisation, mode de réglage fin (`Shift` / `Cmd`) et infobulles contextuelles en dB / ms.

### Installation rapide (Releases GitHub)
* **macOS (Apple Silicon `arm64` & Intel `x86_64`)** :
  Téléchargez et exécutez **`Accessit_Compressor_v1.0.0_GPLv3_macOS_Universal.pkg`** (clic droit > *Ouvrir* au premier lancement) pour installer automatiquement :
  * **VST3** : `/Library/Audio/Plug-Ins/VST3/Accessit Compressor.vst3`
  * **Audio Unit (AU)** : `/Library/Audio/Plug-Ins/Components/Accessit Compressor.component`
  * **Application autonome** : `/Applications/Accessit Compressor.app`
* **Windows PC (64-bit)** :
  Téléchargez **`Accessit_Compressor_v1.0.0_GPLv3_Windows_x64.zip`**, copiez `Accessit Compressor.vst3` dans `C:\Program Files\Common Files\VST3\` ou lancez directement `Accessit Compressor.exe`.

### Compilation depuis les sources (CMake + JUCE 8)

#### Sur macOS (Universal Binary)
```bash
git clone --depth 1 --branch 8.0.4 https://github.com/juce-framework/JUCE.git JUCE
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET="11.0"
cmake --build build --config Release -j\$(sysctl -n hw.ncpu)
```

#### Sur Windows PC (Visual Studio 2022)
Clonez le dépôt puis double-cliquez simplement sur **`build_windows.bat`** (ou exécutez-le dans l'invite de commandes) pour compiler le VST3, l'application Standalone et générer le `.zip` de distribution.

---

## 🇬🇧 English

**Accessit Compressor** is an open-source (**GNU GPLv3**) physical emulation of the late-1970s British **Bandive Accessit Compressor** (1979).

### Key Features
* **1979 Circuit Physical Modeling**:
  * **1N4148 silicon diode rectifier** (Shockley exponential conduction creating a natural, progressive *Soft Knee*).
  * Dual-stage tantalum capacitor envelope driving an ohmic-region **JFET** (2N5457 / BF245 style, ~6:1 ratio with warm 2nd-order harmonics).
  * Single-rail +24 V **TL071 / µA741** output stage modeling subtle *Slew Rate* limiting and asymmetric rail saturation.
  * Left/Right analog component tolerance spread (±2%).
* **Studio-Grade DSP**:
  * **4x** polyphase IIR oversampling for alias-free saturation.
  * Sample-accurate phase-aligned **IN / BYPASS** crossfade (Lagrange fractional delay compensation).
  * **SC 85Hz** switch: toggle between an 85 Hz sidechain high-pass filter for modern mixing or full-bandwidth 1979 detection (`OFF`).
* **UI & Workflow**:
  * Authentic vintage faceplate with animated *Dynamic Range Reduction* VU meter (-20 to +3 dB).
  * Fixed-aspect-ratio resizable vector UI, double-click reset, fine-drag mode (`Shift` / `Cmd`), and auto-hiding dB / ms readouts.

### Quick Install (GitHub Releases)
* **macOS (Apple Silicon `arm64` & Intel `x86_64`)**:
  Run **`Accessit_Compressor_v1.0.0_GPLv3_macOS_Universal.pkg`** (Right-click > *Open* on first run) to install:
  * **VST3**: `/Library/Audio/Plug-Ins/VST3/Accessit Compressor.vst3`
  * **Audio Unit (AU)**: `/Library/Audio/Plug-Ins/Components/Accessit Compressor.component`
  * **Standalone App**: `/Applications/Accessit Compressor.app`
* **Windows PC (64-bit)**:
  Download **`Accessit_Compressor_v1.0.0_GPLv3_Windows_x64.zip`**, copy `Accessit Compressor.vst3` into `C:\Program Files\Common Files\VST3\` or run `Accessit Compressor.exe`.

### Building from Source (CMake + JUCE 8)

#### macOS (Universal Binary)
```bash
git clone --depth 1 --branch 8.0.4 https://github.com/juce-framework/JUCE.git JUCE
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET="11.0"
cmake --build build --config Release -j\$(sysctl -n hw.ncpu)
```

#### Windows PC (Visual Studio 2022)
Clone the repository and double-click **`build_windows.bat`** to automatically build the VST3 plugin, the Standalone `.exe`, and package the release `.zip`.

---

## Licence / License
Distribué sous licence **GNU General Public License v3.0 (GPLv3)**. Voir le fichier [`LICENSE`](LICENSE) pour plus de détails.
