# Genesis

**Mishka Midsummer · The Sims 2 · v0.11.0**

Choose the nose from one side of the family, borrow a grandparent’s brows and let both parents shape the jaw. Genesis gives each newborn a separate set of choices for facial structure, hair, eyes, skin and gender.

### Download · Windows x86

| Game edition | Executable version | Installation ZIP |
| --- | --- | --- |
| Ultimate Collection | 1.17.0.66 | **[Download UC](https://github.com/mishkamidsummer/Genesis/releases/download/v0.11.0/Genesis-0.11.0-UC.zip)** |
| EA App / Origin Legacy | 1.18.0.189 | **[Download EA / Origin Legacy](https://github.com/mishkamidsummer/Genesis/releases/download/v0.11.0/Genesis-0.11.0-EA-Legacy.zip)** |

**Steam Legacy is unsupported.** Pick one ZIP. GitHub’s automatic “Source code” archives are for development.

[Release notes](https://github.com/mishkamidsummer/Genesis/releases/tag/v0.11.0) · [English INI](./MishkaMidsummer_Genesis.ini) · [Source and offline tests](./Genesis-0.11.0-Source.zip) · [SHA-256](./SHA256SUMS.txt)

> **AI disclosure** · AI generated all mod-specific code, tests and documentation. Mishka Midsummer designed the concept and specified the features. The third-party library and font are credited separately.
>
> **KI-Hinweis** · Der gesamte mod-spezifische Code, die Tests und die Dokumentation wurden mit KI erstellt. Konzept und Funktionsvorgaben stammen von Mishka Midsummer. Die verwendete Bibliothek und die Schrift sind separat ausgewiesen.

**Compatibility** · Mishka Midsummer reports that the mod works in game. Both editions passed the offline checks for this release. Back up your neighborhood before installing a new version.

## A face from both sides of the family

![Classic face dialog with independent sources for eight features, a 75 percent parent 1 and 25 percent parent 2 nose, and a blend of two grandparents for the cheeks](./Genesis-Face-Classic.png)

*These images are layout previews made from the compiled dialogs with a fictional family. Windows rendering and scaling can vary in game.*

Pick a relative in **Source A**. Leave **Source B** at **No blend** to take the whole region from A. For a mix, pick another relative in B and drag the slider. The percentages update while you drag. In the example above, the nose is 75% Mia and 25% Leo. The cheeks are half Ben and half Lia.

Genesis interpolates the 3D coordinates before the game weights each facial region. Each end of a slider uses one source. **Confirm** applies the choices. There is no live 3D preview. The source faces stay unchanged.

### Parents and grandparents

P1 and P2 follow the game’s parent order. GP1a and GP1b belong to P1’s family, GP2a and GP2b to P2’s. German dialogs use E and GE. Parents can be paired with each other, with grandparents or you can combine two grandparents. Only distinct relatives with usable data appear. If geometry cannot be matched, that region retains the game’s result.

<details>
<summary>View both parents and four grandparents in the source list</summary>

![Open Source A list in the Starship theme with two parents and four grandparents](./Genesis-Relatives.png)

</details>

### Random selection

By default **Random** mixes both parents. Each independent row gets its own percentage from 1 to 99 for parent 2. Selecting **Random** in A leaves only that row automatic. **Random selection** at the bottom or closing the dialog makes the entire page automatic. `Face=0` applies the same rules without opening the face dialog.

- Set `MixParentsOnRandom=0` to let the game pick one parent per automatic group. Manual sliders remain available.
- Set both random bounds to `50` for an even split every time. Manual sliders still start at `InitialPercentB`.
- Grandparents are selectable by default. To include them in random decisions, set `IncludeInRandom=1`. Each group then gets a 25% chance of one eligible grandparent by default. Otherwise the normal parent rule applies.

### Independent Face Inheritance

**Independent Face Inheritance is included in Genesis.** By default, mouth and cheeks can differ, as can eye shape and cheekbones. The full list is nose, brows, mouth, cheeks, eye shape, cheekbones, jaw and ears. Turn off either split to share one choice, slider and random result between the linked features.

The included module also handles independent parent rolls in supported two-parent Create a Sim sessions. It respects both split switches and gives priority to the face dialog’s choices at birth. The grandparent selectors and geometric blends are birth features. They do not appear in CAS or edit existing Sims.

<details>
<summary>View six groups with both pairs linked</summary>

![Clean face dialog with Mouth plus cheeks and Eyes plus cheekbones sharing a slider](./Genesis-Linked.png)

</details>

## Four themes, one download per edition

Change one line in the English INI beside the ASI files and restart the game. The same download includes all four themes. Any missing or unrecognized theme defaults to Classic. The setting is case-insensitive and affects only this mod’s dialogs.

```ini
[UI]
Theme=Classic
```

| `Classic` · original blue, default | `Starship` · dark |
| :---: | :---: |
| ![Classic blue dialog](./Genesis-Face-Classic.png) | ![Dark Starship dialog](./Genesis-Face-Starship.png) |
| **`Clean` · light** | **`Pink` · rose** |
| ![Light Clean dialog](./Genesis-Face-Clean.png) | ![Pink dialog](./Genesis-Face-Pink.png) |

## Other choices at birth

| Hair color | Eye color |
| :---: | :---: |
| ![Hair inheritance with the more dominant gene automatically expressed](./Genesis-Hair.png) | ![Eye inheritance with two equally dominant genes and the second one expressed](./Genesis-Eyes.png) |
| Choose an inherited gene from each parent. A more dominant gene is expressed automatically. | When both genes are equally dominant, choose which one is expressed or leave it to the game. |
| **Skin color** | **Gender** |
| ![Skin slider showing a target and the nearest installed genetic value](./Genesis-Skin.png) | ![Gender prompt offering Keep and Change](./Genesis-Gender.png) |
| Pick a target genetic value. Genesis uses a nearest eligible installed skin. The texture depends on the skin. | Keep the game’s choice or change it. Multiple births receive a separate choice for each baby. |

## Installation

1. Close the game. Download the ZIP for your edition above. A working ASI loader is required separately.
2. Remove older Genesis, Independent Face Inheritance, BirthChoice, BabyGenderChoice and diagnostic ASIs from the active loader folder. Keep backups of custom INIs.
3. Extract the **four ASIs and one English INI** into that same loader folder. Keep their filenames. The package Downloads folder does not load ASIs. Existing custom `MishkaMidsummer_GenesisSkins.ini` entries can stay.
4. Choose settings in `MishkaMidsummer_Genesis.ini`. The dialogs follow the game language in English or German. Restart the game after changes.

| Module | Purpose |
| --- | --- |
| FacialCustomization | Family sources, sliders and random facial geometry at birth |
| IndependentFaceInheritance | Independent cheek and cheekbone inheritance in eligible two-parent faces |
| ColorChoice | Hair, eye and skin choices |
| GenderChoice | Gender prompt for each baby |

## English INI reference

| Section | Key | Default | Effect |
| --- | --- | --- | --- |
| UI | Theme | Classic | Classic, Starship, Clean or Pink |
| Grandparents | Enabled | 1 | 0 disables all grandparent lookups, choices, blends and rolls. |
| Grandparents | Selectable | 1 | 0 hides grandparents in both lists. The random setting stays independent. |
| Grandparents | IncludeInRandom | 0 | 1 makes eligible grandparents available to automatic groups. |
| Grandparents | ChancePercent | 25 | Total chance per group, shared evenly among available grandparents, from 0 to 100. |
| FaceRegions | SeparateMouthAndCheeks | 1 | 0 links mouth and cheeks. |
| FaceRegions | SeparateEyesAndCheekbones | 1 | 0 links eye shape and cheekbones. |
| Blending | Enabled | 1 | 0 disables manual and automatic geometry blending. |
| Blending | InitialPercentB | 50 | Manual starting share for B from 0 to 100. |
| Blending | MixParentsOnRandom | 1 | 0 keeps manual sliders and switches automatic parent choices to a single source. |
| Blending | RandomMinPercentB | 1 | Lowest automatic share of parent 2. |
| Blending | RandomMaxPercentB | 99 | Highest automatic share of parent 2. Equal bounds fix the ratio. |
| Dialogs | Gender, HairColor, EyeColor, Skin, Face | 1 each | 0 skips that page. A skipped face page follows the configured random rules. |

## Development

The UC 0.9.2 grandparent build served as a behavior reference. Its full source was unavailable. The implementation builds on the 0.8.9 source with the family lookup restored and extended to EA / Origin. This version includes Independent Face Inheritance 0.2.1. On startup, each edition verifies the supported game code. Incompatible builds can disable a module or leave only parental options.

The themes use the mod’s own Windows controls and colors. They need no extra UI download. MinHook and HDE notices are embedded in every ASI and included in the source. Font provenance is recorded in `FONT_PROVENANCE.txt`. No game executable, capture or save file is included.

Build with Zig 0.13.0 by running `bash build.sh` in the extracted source directory. The `out` folder contains one directory per edition. See `TESTING.md` for the offline tests, required local reference inputs and gameplay checklist.
