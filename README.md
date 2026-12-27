# Accessit Compressor v1.1.0

[![License: GPL v3](https://shields.io)](https://gnu.org)
[![Platform: macOS & Windows](https://shields.io)](#)
[![Formats: VST3 | AU | Standalone](https://shields.io)](#)

---

## 🇫🇷 Français

**Accessit Compressor** est une émulation open-source (sous licence **GNU GPLv3**) du compresseur analogique britannique **Bandive Accessit Compressor** (1979).

### 1. À propos de la machine d'origine (Bandive Limited, 1979)
Conçu au Royaume-Uni par **Bandive Limited** (Adrian Oram et Dave Collins, également créateurs de la réverbe *Great British Spring*), l'**Accessit Compressor** appartenait à une série de processeurs compacts au format tiers de rack alimentés en 24 V DC.
* **Topologie analogique** : Circuit à transistor à effet de champ (**JFET**) offrant un **coude doux (*Soft Knee*)** et un taux de compression fixe autour de **6:1**.
* **Ergonomie minimaliste** : Sur cette révision d'usine, le niveau d'entrée (**INPUT**, faisant office de seuil et de dosage harmonique) et le relâchement (**RELEASE**, de 100 ms à 2 s) sont contrôlés sous l'œil d'un vumètre analogique *Dynamic Range Reduction*.

### 2. Commandes studio ajoutées (v1.1.0) & Presets
* **Menu de 8 presets d'usine** : Cliquez directement sur le logo jaune **Accessit** (en haut à gauche) pour charger instantanément un réglage type (*Default 1979 Factory*, *Lead Vocal*, *Spoken Word / Rap*, *Electric Bass 1979 Full-Band*, *Acoustic Guitar*, *Electric Guitar Sustain*, *Snare Punch*, *Drum Room Parallel Smash*).
* **Contrôle de niveau de sortie (`OUT`)** : Réglage fin de `-12 dB` à `+12 dB` sous le vumètre pour compenser le gain lorsque vous poussez l'entrée JFET.
* **Compression parallèle intégrée (`MIX`)** : Dosage *Dry/Wet* de `0 %` à `100 %` aligné en phase au sample près grâce à la ligne à retard Lagrange.
* **Sélecteur de temps d'attaque (`ATK`)** : Basculez en un clic entre **0.5 ms** (rapide), **1.5 ms** (valeur d'usine 1979) et **5.0 ms** (laisse passer l'impact des transitoires).
* **Sélecteur `SC 85Hz`** : Filtre passe-haut sidechain commutable (`85 Hz` pour un bas du spectre net, ou `OFF` pour la réponse pleine bande d'époque).

### 3. Exemples de réglages types

| Source audio | INPUT (1–10) | RELEASE (1–10) | ATK | SC 85Hz | MIX | Réduction (VU) | Résultat sonore |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Voix chantée (Lead)** | **4.8** | **3.5** (~450 ms) | **1.5 ms** | **ON** | **100 %** | **-4 à -7 dB** | Stabilise la voix au premier plan tout en préservant les respirations. |
| **Voix parlée / Rap** | **5.8** | **2.0** (~220 ms) | **0.5 ms** | **ON** | **100 %** | **-6 à -10 dB** | Apporte densité, présence et régularité sur chaque syllabe. |
| **Basse électrique** | **5.2** | **4.2** (~600 ms) | **5.0 ms** | **OFF** | **100 %** | **-5 à -8 dB** | Réponse pleine bande 1979 : lisse le jeu avec du « gras » analogique. |
| **Guitare acoustique** | **4.2** | **3.2** (~380 ms) | **1.5 ms** | **ON** | **85 %** | **-3 à -6 dB** | Égalise les attaques de médiator sans alourdir les graves. |
| **Guitare électrique** | **6.0** | **5.0** (~800 ms) | **1.5 ms** | **ON** | **100 %** | **-6 à -10 dB** | Allonge le *sustain* avec une saturation asymétrique JFET douce. |
| **Caisse claire (Snare)** | **5.8** | **2.0** (~220 ms) | **5.0 ms** | **ON** | **80 %** | **-5 à -8 dB** | Dompte la crête initiale et épaissit le corps du fût. |
| **Room Batterie** | **7.8** | **1.5** (FAST) | **0.5 ms** | **OFF** | **45 %** | **-10 à -15 dB** | Écrasement parallèle années 70 faisant remonter l'ambiance de pièce. |

### 4. Architecture technique & Installation
* **Modélisation physique (1979)** : Redresseur à diodes silicium **1N4148** (équation de Shockley), double enveloppe capacitive tantale, canal **JFET** en région ohmique, étage de sortie **TL071 / µA741** (+24 V simple rail avec *Slew Rate* et saturation asymétrique) et micro-dispersion stéréo L/R (±2 %).
* **Qualité DSP Studio** : Suréchantillonnage **4x** polyphasé IIR sans aliasing, commutation **IN / BYPASS** et mixage parallèle alignés en phase au sample près (ligne à retard Lagrange).
* **macOS (Apple Silicon `arm64` & Intel `x86_64`)** : Exécutez `Accessit_Compressor_v1.1.0_GPLv3_macOS_Universal.pkg` (clic droit > *Ouvrir* au premier lancement) pour installer VST3, Audio Unit (AU) et l'application Standalone dans `/Applications`.
* **Windows PC (64-bit)** : Téléchargez `Accessit_Compressor_v1.1.0_GPLv3_Windows_x64.zip` ou lancez `build_windows.bat` pour compiler avec Visual Studio.

---

## 🇬🇧 English

**Accessit Compressor** is an open-source (**GNU GPLv3**) physical emulation of the late-1970s British **Bandive Accessit Compressor** (1979).

### 1. About the Original Hardware (Bandive Limited, 1979)
Designed in the UK by **Bandive Limited** (Adrian Oram and Dave Collins, creators of the *Great British Spring* reverb), the **Accessit Compressor** was a compact 1/3-rack unit powered by an external 24 V DC supply, featuring a **JFET** topology with a progressive **Soft Knee** and a fixed ~**6:1** ratio.

### 2. New Studio Controls (v1.1.0) & Built-in Presets
* **8 Factory Presets Menu**: Click the yellow **Accessit** logo (top-left) to instantly load ready-to-use presets (*Default 1979 Factory*, *Lead Vocal*, *Spoken Word / Rap*, *Electric Bass 1979 Full-Band*, *Acoustic Guitar*, *Electric Guitar Sustain*, *Snare Punch*, *Drum Room Parallel Smash*).
* **Output Trim (`OUT`)**: `-12 dB` to `+12 dB` fine output level control for effortless gain staging when driving the JFET input stage.
* **Parallel Compression (`MIX`)**: `0%` to `100%` phase-accurate Dry/Wet blend (Lagrange fractional delay compensated).
* **Selectable Attack Time (`ATK`)**: Cycle between **0.5 ms** (Fast), **1.5 ms** (1979 Stock), and **5.0 ms** (Punch).
* **`SC 85Hz` Switch**: Toggle between an 85 Hz sidechain high-pass filter (`ON`) or full-bandwidth 1979 detection (`OFF`).

### 3. Suggested Starting Presets

| Audio Source | INPUT (1–10) | RELEASE (1–10) | ATK | SC 85Hz | MIX | Target GR | Sonic Result |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Lead Vocals** | **4.8** | **3.5** (~450 ms) | **1.5 ms** | **ON** | **100%** | **-4 to -7 dB** | Keeps vocals upfront while preserving natural breaths. |
| **Spoken Word / Rap** | **5.8** | **2.0** (~220 ms) | **0.5 ms** | **ON** | **100%** | **-6 to -10 dB** | Adds presence, density, and syllable consistency. |
| **Electric Bass** | **5.2** | **4.2** (~600 ms) | **5.0 ms** | **OFF** | **100%** | **-5 to -8 dB** | Full-bandwidth 1979 response with warm low-end weight. |
| **Acoustic Guitar** | **4.2** | **3.2** (~380 ms) | **1.5 ms** | **ON** | **85%** | **-3 to -6 dB** | Evens out pick transients without boominess. |
| **Electric Guitar** | **6.0** | **5.0** (~800 ms) | **1.5 ms** | **ON** | **100%** | **-6 to -10 dB** | Extends sustain with subtle asymmetric JFET warmth. |
| **Snare Drum** | **5.8** | **2.0** (~220 ms) | **5.0 ms** | **ON** | **80%** | **-5 to -8 dB** | Controls stick transient and thickens shell body. |
| **Drum Room** | **7.8** | **1.5** (FAST) | **0.5 ms** | **OFF** | **45%** | **-10 to -15 dB** | Aggressive 70s parallel room squash bringing out ambience. |

### 4. Quick Install & Build
* **macOS (Universal Binary)**: Run `Accessit_Compressor_v1.1.0_GPLv3_macOS_Universal.pkg` (Right-click > *Open* on first run) to install VST3, Audio Unit (AU), and Standalone app into `/Applications`.
* **Windows PC (64-bit)**: Download `Accessit_Compressor_v1.1.0_GPLv3_Windows_x64.zip` or run `build_windows.bat` to build with Visual Studio.

---

## Licence / License
Distribué sous licence **GNU General Public License v3.0 (GPLv3)**. Voir [`LICENSE`](LICENSE).
