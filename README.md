# Accessit Compressor v1.0.0

[![License: GPL v3](https://shields.io)](https://gnu.org)
[![Platform: macOS & Windows](https://shields.io)](#)
[![Formats: VST3 | AU | Standalone](https://shields.io)](#)

---

<p align="center">
  <img src="assets/screenshot.png" alt="Accessit Compressor Interface" width="720">
</p>

## 🇫🇷 Français

**Accessit Compressor** est une émulation open-source (sous licence **GNU GPLv3**) du compresseur analogique britannique **Bandive Accessit Compressor** (1979).

### 1. À propos de la machine d'origine (Bandive Limited, 1979)
Conçu au Royaume-Uni par **Bandive Limited** (Adrian Oram et Dave Collins, également créateurs de la réverbe *Great British Spring*), l'**Accessit Compressor** appartenait à une série de processeurs compacts au format tiers de rack alimentés en 24 V DC.
* **Topologie analogique** : Circuit à transistor à effet de champ (**JFET**) offrant un **coude doux (*Soft Knee*)** et un taux de compression fixe autour de **6:1**.
* **Ergonomie minimaliste** : Sur cette révision d'usine, l'attaque rapide (~1,5 ms) et le gain de sortie sont gérés en interne. L'utilisateur contrôle le niveau d'entrée (**INPUT**, faisant office de seuil et de dosage harmonique) et le relâchement (**RELEASE**, de 100 ms à 2 s), avec un vumètre analogique *Dynamic Range Reduction*.

### 2. Avantages audio et exemples de réglages types
* **Contrôle naturel sans pompage excessif** : Le *Soft Knee* issu des diodes silicium contient les écarts de niveau tout en préservant l'expression naturelle.
* **Épaississement harmonique vintage** : Pousser *Input* génère la 2e harmonique chaude typique du canal JFET et des étages transistors britanniques de 1979.
* **Polyvalence grâce au sélecteur `SC 85Hz`** : Activé (`ON`), il garde le bas du spectre propre ; coupé (`OFF`), il réagit en pleine bande comme l'appareil d'époque.

| Source audio | INPUT (1–10) | RELEASE (1–10) | SC 85Hz | Réduction (VU) | Résultat sonore |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Voix chantée (Lead)** | **4 à 5.5** | **3 à 4** (~400 ms) | **ON** | **-4 à -7 dB** | Stabilise la voix au premier plan tout en préservant les respirations. |
| **Voix parlée / Rap** | **5 à 6.5** | **1.5 à 2.5** (~220 ms) | **ON** | **-6 à -10 dB** | Apporte densité, présence et régularité sur chaque syllabe. |
| **Basse électrique** | **4.5 à 6** | **3.5 à 5** (~600 ms) | **OFF** | **-5 à -8 dB** | Réponse pleine bande 1979 : lisse le jeu avec du « gras » analogique. |
| **Guitare acoustique** | **3.5 à 5** | **2.5 à 4** (~350 ms) | **ON** | **-3 à -6 dB** | Égalise les attaques de médiator sans alourdir les graves. |
| **Guitare électrique** | **5 à 7** | **4 à 6** (~800 ms) | **ON** | **-6 à -10 dB** | Allonge le *sustain* avec une saturation asymétrique JFET douce. |
| **Caisse claire (Snare)** | **5 à 6.5** | **1.5 à 2.5** (~220 ms) | **ON** | **-5 à -8 dB** | Dompte la crête initiale et épaissit le corps du fût. |
| **Room Batterie** | **6.5 à 8.5** | **1 à 2** (FAST) | **OFF** | **-10 à -15 dB** | Écrasement nerveux années 70 faisant remonter l'ambiance de pièce. |

### 3. Architecture technique du plugin développé
* **Modélisation physique du circuit (1979)** :
  * Redresseur à diodes silicium **1N4148** (équation exponentielle de Shockley générant un *Soft Knee* progressif naturel).
  * Double enveloppe capacitive (mémoire tantale rapide + lente) pilotant un transistor **JFET** (type 2N5457 / BF245) en région ohmique (~6:1, 2e harmonique chaude).
  * Étage de sortie **TL071 / µA741** alimenté sous +24 V simple rail avec limitation douce de vitesse de balayage (*Slew Rate*) et saturation asymétrique.
  * Micro-dispersion analogique gauche/droite (±2 % de tolérance sur les composants) et loi logarithmique authentique des potentiomètres carbone.
* **Qualité DSP Studio** :
  * Suréchantillonnage **4x** polyphasé IIR sans aliasing.
  * Commutation **IN / BYPASS** alignée en phase au sample près (ligne à retard Lagrange) avec fondu anti-clic et code 100 % verrouillé temps réel (*Real-Time Safe*).
  * Sélecteur **SC 85Hz** : filtre passe-haut sidechain commutable (`85 Hz` ou `OFF`).
* **Ergonomie & Design** :
  * Façade fidèle à l'unité matérielle d'origine avec vumètre analogique *Dynamic Range Reduction* (-20 à +3 dB).
  * Fenêtre vectorielle redimensionnable proportionnellement, double-clic de réinitialisation, mode de réglage fin (`Shift` / `Cmd`) et infobulles contextuelles en dB / ms.

### 4. Installation & Compilation
* **macOS (Apple Silicon `arm64` & Intel `x86_64`)** : Exécutez `Accessit_Compressor_v1.0.0_GPLv3_macOS_Universal.pkg` (clic droit > *Ouvrir* au premier lancement) pour installer VST3, Audio Unit (AU) et l'application Standalone dans `/Applications`.
* **Windows PC (64-bit)** : Téléchargez `Accessit_Compressor_v1.0.0_GPLv3_Windows_x64.zip` ou lancez `build_windows.bat` pour compiler automatiquement avec Visual Studio 2022.

---

## 🇬🇧 English

**Accessit Compressor** is an open-source (**GNU GPLv3**) physical emulation of the late-1970s British **Bandive Accessit Compressor** (1979).

### 1. About the Original Hardware (Bandive Limited, 1979)
Designed in the UK by **Bandive Limited** (Adrian Oram and Dave Collins, creators of the *Great British Spring* reverb), the **Accessit Compressor** was a compact 1/3-rack unit powered by an external 24 V DC supply.
* **Analog Topology**: Field-Effect Transistor (**JFET**) circuit featuring a progressive **Soft Knee** and a fixed ~**6:1** compression ratio.
* **Minimalist Workflow**: Fast attack (~1.5 ms) and makeup gain are internally calibrated. Front-panel controls include **INPUT** (threshold & harmonic drive) and **RELEASE** (100 ms to 2 s), monitored via a *Dynamic Range Reduction* VU meter.

### 2. Sonic Advantages & Suggested Starting Presets
* **Musical Leveling Without Pumping**: The silicon diode soft knee smooths dynamic peaks naturally without sounding overly squashed.
* **1970s Harmonic Thickening**: Driving *Input* introduces warm 2nd-order harmonics from the JFET channel and single-rail op-amp stage.
* **Switchable `SC 85Hz` Filter**: Engage it (`ON`) to keep low-end tight in modern mixes, or switch it `OFF` for full-bandwidth 1979 response.

| Audio Source | INPUT (1–10) | RELEASE (1–10) | SC 85Hz | Target GR | Sonic Result |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Lead Vocals** | **4 to 5.5** | **3 to 4** (~400 ms) | **ON** | **-4 to -7 dB** | Keeps vocals upfront while preserving natural breaths. |
| **Spoken Word / Rap** | **5 to 6.5** | **1.5 to 2.5** (~220 ms) | **ON** | **-6 to -10 dB** | Adds presence, density, and syllable consistency. |
| **Electric Bass** | **4.5 to 6** | **3.5 to 5** (~600 ms) | **OFF** | **-5 to -8 dB** | Full-bandwidth 1979 response with warm low-end weight. |
| **Acoustic Guitar** | **3.5 to 5** | **2.5 to 4** (~350 ms) | **ON** | **-3 to -6 dB** | Evens out pick transients without boominess. |
| **Electric Guitar** | **5 to 7** | **4 to 6** (~800 ms) | **ON** | **-6 to -10 dB** | Extends sustain with subtle asymmetric JFET warmth. |
| **Snare Drum** | **5 to 6.5** | **1.5 to 2.5** (~220 ms) | **ON** | **-5 to -8 dB** | Controls stick transient and thickens shell body. |
| **Drum Room** | **6.5 to 8.5** | **1 to 2** (FAST) | **OFF** | **-10 to -15 dB** | Aggressive 70s room squash bringing out ambience. |

### 3. Plugin Technical Architecture
* **1979 Physical Circuit Modeling**:
  * **1N4148** silicon diode rectifier (Shockley exponential conduction creating a natural progressive *Soft Knee*).
  * Dual tantalum capacitor envelope driving an ohmic-region **JFET** (2N5457 / BF245 style, ~6:1 ratio with warm 2nd-order harmonics).
  * Single-rail +24 V **TL071 / µA741** output stage modeling subtle *Slew Rate* limiting and asymmetric rail saturation.
  * ±2% L/R analog component tolerance spread and authentic logarithmic carbon potentiometer tapers.
* **Studio-Grade DSP**:
  * **4x** polyphase IIR oversampling for alias-free saturation.
  * Sample-accurate phase-aligned **IN / BYPASS** crossfade (Lagrange fractional delay compensation), click-free parameter smoothing, and 100% real-time safe processing.
  * **SC 85Hz** switch: toggle between an 85 Hz sidechain high-pass filter or full-bandwidth 1979 detection (`OFF`).
* **UI & Workflow**:
  * Authentic vintage faceplate with animated *Dynamic Range Reduction* VU meter (-20 to +3 dB).
  * Fixed-aspect-ratio resizable vector UI, double-click reset, fine-drag mode (`Shift` / `Cmd`), and auto-hiding dB / ms readouts.

### 4. Quick Install & Build
* **macOS (Universal Binary)**: Run `Accessit_Compressor_v1.0.0_GPLv3_macOS_Universal.pkg` (Right-click > *Open* on first run) to install VST3, Audio Unit (AU), and Standalone app into `/Applications`.
* **Windows PC (64-bit)**: Download `Accessit_Compressor_v1.0.0_GPLv3_Windows_x64.zip` or run `build_windows.bat` with Visual Studio 2022.

---

## Licence / License
Distribué sous licence **GNU General Public License v3.0 (GPLv3)**. Voir [`LICENSE`](LICENSE).
