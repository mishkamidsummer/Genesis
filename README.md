# Genesis

**Mishka Midsummer · The Sims 2 · v0.11.0**  
**Programming languages** · [C (C11)](./independent_face.c) and inline x86 assembly for the ASI modules · Python for tests and tooling · Bash for builds

[English](#english) · [Deutsch](#deutsch)

## English

Give a baby one parent’s nose, the other parent’s mouth and a grandparent’s cheeks. **Choose one relative per feature** or leave any row on **Random**. You can also pick hair and eye genes, choose a skin from the family’s range and keep or change the gender the game picked.

### Download · Windows x86

| Game edition | Executable version | Installation ZIP |
| --- | --- | --- |
| Ultimate Collection | 1.17.0.66 | **[Download UC](https://github.com/mishkamidsummer/Genesis/releases/download/v0.11.0-ini1/Genesis-0.11.0-UC.zip)** |
| EA App / Origin Legacy | 1.18.0.189 | **[Download EA / Origin Legacy](https://github.com/mishkamidsummer/Genesis/releases/download/v0.11.0-ini1/Genesis-0.11.0-EA-Legacy.zip)** |

**Updating 0.11.0** · Keep your ASIs. In `MishkaMidsummer_Genesis.ini`, set `Enabled=0` under `[Blending]` and restart the game. This is the only setting that changed. The new downloads include this setting.

**Steam Legacy is unsupported.** Pick one ZIP. GitHub’s automatic “Source code” archives are for development.

[Release notes](https://github.com/mishkamidsummer/Genesis/releases/tag/v0.11.0-ini1) · [English INI](./MishkaMidsummer_Genesis.ini) · [Source and offline tests](./Genesis-0.11.0-Source.zip) · [SHA-256](./SHA256SUMS.txt)

**Compatibility** · Mishka Midsummer has confirmed the mod in game. The updated INI was checked offline with both editions. Back up your neighborhood before installing a new version.

## Choices at birth

[Face](#a-face-from-both-sides-of-the-family) · [Optional Face Blend](#optional-face-blend) · [Gender](#gender) · [Hair color](#hair-color) · [Eye color](#eye-color) · [Skin color](#skin-color) · [Alien and special skins](#alien-and-special-skins) · [Installation](#installation) · [INI settings](#english-ini-reference)

Each baby gets a separate set of choices. Leave any trait to the game and choose the others yourself. For example, set `HairColor=0` under `[Dialogs]` to skip hair color every time while keeping eye and skin choices available.

*All previews show the default Classic UI. They use the compiled dialogs with a fictional family and example genetic values. The game language, Windows settings and installed custom content can change what you see.*

## A face from both sides of the family

**The default face menu has one list per feature.** Open the list next to **Nose**, choose a name and repeat for any other features you want to decide. Click **Confirm** to keep your choices. There are no percentages to set.

![Classic face menu showing Mia’s nose, Ava’s brow shape, Leo’s mouth, Ben’s cheeks and two rows left on Random](./Genesis-Face-Simple.png)

In this example, the baby gets **Mia’s nose and jaw**, **Leo’s mouth**, **Ava’s brow shape**, **Ben’s cheeks** and **Lia’s ears**. The game picks a parent separately for eye shape and cheekbones. Eye color has its own [dialog](#eye-color).

### Parents and grandparents

![Classic Nose list open with Random, both parents and four grandparents](./Genesis-Relatives.png)

**P1** and **P2** follow the game’s parent order. Check the names. **GP1a** and **GP1b** are the parents of P1. **GP2a** and **GP2b** are the parents of P2. In German these labels start with **E** and **GE**. The list includes only distinct relatives with usable data. If a face cannot be matched, the game keeps its own result for that feature.

### Random selection

| To do this | Choose |
| --- | --- |
| Pick only the nose | Choose a name for **Nose**, leave the other rows on **Random** and click **Confirm**. |
| Keep some choices and leave the rest to the game | Set just those rows to **Random** and click **Confirm**. By default, the game picks one parent per random row. |
| Start over with a fully automatic face | Click **Random selection** or close the window with **X**. This discards all choices on the face page. |
| Skip the face window at every birth | Set `Face=0` under `[Dialogs]`. The same random rules apply. |

Grandparents are available for manual choices by default. To include them in random rolls too, set `IncludeInRandom=1` under `[Grandparents]`. Each automatic row then has a 25% chance of taking one eligible grandparent’s feature. The remaining rolls use the parent rule.

### Independent Face Inheritance

**Independent Face Inheritance is included.** By default, mouth and cheeks have separate lists, as do eye shape and cheekbones. To make either pair share one choice and one random roll, set its switch to `0` under `[FaceRegions]`.

<details>
<summary>Use six rows instead of eight</summary>

```ini
[FaceRegions]
SeparateMouthAndCheeks=0
SeparateEyesAndCheekbones=0
```

![Classic face menu with one list for Mouth plus cheeks and another for Eyes plus cheekbones](./Genesis-Linked.png)

Here **Mouth + cheeks** both come from Leo. **Eyes + cheekbones** share one random choice.

</details>

The module also handles independent parent rolls in supported two-parent Create a Sim sessions. It respects both split switches and gives priority to the face dialog’s choices at birth. Grandparent selection and Face Blend are available at birth only. They do not edit existing Sims.

### Optional Face Blend

Use the slider to combine two relatives’ features. To enable it, change `Enabled=0` to `Enabled=1` under `[Blending]` and restart the game. The other settings in that section only apply while Face Blend is on.

![Classic Face Blend menu with a nose from Mia and Leo and cheeks from Ben and Lia](./Genesis-Face-Classic.png)

Choose a relative in **Source A**. Leave **Source B** at **No blend** to keep that feature from A alone. To combine two relatives, choose a different name in B and drag the slider. The example uses **75% Mia and 25% Leo** for the nose and equal shares of Ben and Lia for the cheeks. Two parents, a parent and a grandparent, or two grandparents can contribute to one feature.

**Random** now mixes both parents when `MixParentsOnRandom=1`. Each independent row draws a share from 1% to 99% for parent 2. Set both random bounds to `50` for equal shares. To keep the sliders and have **Random** choose just one parent, set `MixParentsOnRandom=0`. A successful grandparent roll always uses one grandparent.

Genesis combines the 3D coordinates before the game weights each region. Percentages update as you drag. There is no live 3D preview. The relatives’ faces stay unchanged.

## Gender

The game has already chosen a girl or a boy when this window appears. **Keep** accepts that result. **Change** switches to the other option immediately. Closing the window with **X** keeps the original result.

![Classic gender dialog offering to keep the girl the game chose or change to a boy](./Genesis-Gender.png)

For twins, you can keep the first baby’s result and change the second. Check the result shown in each window before choosing.

## Hair color

**Choose one hair gene from each parent.** The game assigns **Parent 1** and **Parent 2**. Check the names beside them to see which is which. Open a parent’s list to see the two genes that Sim carries, including a color you may never have seen on that Sim. **Gene 1** and **Gene 2** identify the two slots. Either slot can hold a dominant or recessive gene.

![Classic hair dialog with Mia’s list open, offering Random, Brown or Red](./Genesis-Hair-Genes.png)

Mia can pass on **Brown** or **Red**. Leo can pass on **Black** or **Blond**. Choose Mia’s **Brown** and Leo’s **Blond**, then look at **Expressed**. In this example Brown is more dominant, so the field is locked to Brown. The baby has brown hair and still carries Blond, which they can pass on to a future child.

![Classic hair dialog showing Brown and Blond inherited, with Brown automatically expressed](./Genesis-Hair.png)

### Leaving part of the choice to the game

| Control | Result |
| --- | --- |
| **Random** in one parent’s list | The game picks one of that parent’s two genes. Your choice for the other parent still counts. |
| **Random** in **Expressed** | Keep the inherited pair and let the game decide which color shows when dominance is equal. |
| **Confirm** | Use the choices on this page, including any fields left on **Random**. |
| **Random selection** or **X** | Discard the selections on this entire color page. Choices on other pages stay intact. |

<details>
<summary>Example · Always inherit Blond from Leo, then let Mia’s gene decide whether it shows</summary>

![Classic hair dialog with Mia set to Random, Leo passing on Blond and Leo selected under Expressed](./Genesis-Hair-Random.png)

Choose **Random** for Mia, **Blond** for Leo and **Parent 2** under **Expressed**. Click **Confirm**. If Mia passes on Red, the two genes in this example are equally dominant and Blond shows. If Mia passes on Brown, Brown wins automatically. Either way, the baby inherits Blond.

</details>

## Eye color

The same controls apply to eyes. **Expressed** lets you break a tie between two equally dominant genes. In this example Mia passes on **Dark Blue** and Leo passes on **Brown**.

![Classic eye dialog with equally dominant Dark Blue and Brown genes and Parent 2 selected under Expressed](./Genesis-Eyes.png)

| Choose under **Expressed** | Visible eye color | Other inherited gene |
| --- | --- | --- |
| **Parent 1** | Dark Blue | Brown |
| **Parent 2** | Brown | Dark Blue |
| **Random** | The game chooses between the two | The baby still inherits both |

**A grey parent field** means both gene slots contain the same gene. Genesis can skip the page when every outcome is fixed. If dominance information is unavailable, the game decides which inherited color shows.

<details>
<summary>Example · A fixed parent gene and custom eye colors</summary>

![Classic eye dialog showing a fixed Lustre Amethyst gene and Poppet Amber selected for the second parent](./Genesis-Eyes-Custom.png)

Mia has two copies of **Lustre – Amethyst**, so her row is fixed. Choose **Poppet – Amber** for Leo and select **Parent 2** to show Amber in this example. Genesis recognizes a number of custom eye colors by their identifiers. The available choices and dominance values depend on the family’s genes and your installed content.

</details>

*For PlantSims, leaves and plant skin can cover the inherited colors.*

## Skin color

Move the slider between the lowest and highest eligible genetic skin values. **Apply** uses the closest available skin. The slider selects an installed texture without blending two skins. Several positions can produce the same result. Custom skins with suitable genetic values can also appear in the range.

![Classic skin slider with a target of 0.58, a nearest available value of 0.5 and one closest skin](./Genesis-Skin.png)

| Readout | Meaning in this example |
| --- | --- |
| **Target genetic skin value** | The slider is at 60% of the range from 0.1 to 0.9, giving a target of **0.58**. |
| **Nearest available skin value** | The closest eligible skin has a value of **0.5**. This is the skin **Apply** selects. |
| **Equally close skins** | **1** means there is a single closest match. With several matches, Genesis keeps the game’s original pick if it is among them. Otherwise it uses the existing roll to break the tie. |

**Random** or **X** leaves the skin choice automatic. Parents who share the same skin skip the range slider. If only one parent supplies a usable numeric value, the target can be fixed to that value.

### Alien and special skins

When a parent carries an eligible special skin, **Skin Selection** can offer another way to choose the baby’s visible skin. A parent can pass on a special skin even when they have a different visible skin.

![Classic Skin Selection menu with Skin Range, Alien or Special Skin, and Random](./Genesis-Skin-Selection.png)

- **Skin Range** opens the numeric slider when a range is available.
- **Alien / Special Skin** lists installed special skins found in the parents’ genes, including carried genes. Pick one and click **Apply** to use that texture.
- **Random** leaves the choice automatic and skips the follow-up windows.

<details>
<summary>Example · Identifying a special skin and configuring geneticized alien skins</summary>

![Classic special skin list showing a fictional Moonstone skin and its identifier](./Genesis-Skin-Special.png)

The identifier in brackets distinguishes skins with similar names. Moonstone and its identifier are fictional examples. If both parents have special skins with no numeric range, the menu omits **Skin Range**. A fixed outcome can skip the menu entirely.

Genesis treats skins with a genetic value of zero or less as special. For a custom alien skin with a positive value, create or edit the optional `MishkaMidsummer_GenesisSkins.ini` beside the ASIs. Under `[AlienSkins]`, enter the skin’s own 36-character GUID followed by `=1` on its own line. Restart the game. This only changes how Genesis classifies that skin. A parent must still carry it.

</details>

## Installation

1. Close the game. Download the ZIP for your edition above. A working ASI loader is required separately.
2. Remove older Genesis, Independent Face Inheritance, BirthChoice, BabyGenderChoice and diagnostic ASIs from the active loader folder. Keep backups of custom INIs.
3. Extract the **four ASIs and one English INI** into that same loader folder. Keep their filenames. The package Downloads folder does not load ASIs. Existing custom `MishkaMidsummer_GenesisSkins.ini` entries can stay.
4. Choose settings in `MishkaMidsummer_Genesis.ini`. The dialogs follow the game language in English or German. Restart the game after changes.

| Module | Purpose |
| --- | --- |
| FacialCustomization | One relative per feature at birth, with optional Face Blend |
| IndependentFaceInheritance | Independent cheek and cheekbone inheritance in eligible two-parent faces |
| ColorChoice | Hair, eye and skin choices |
| GenderChoice | Gender prompt for each baby |

## English INI reference

Defaults below refer to the **included INI**. Keep it beside the ASIs. Without a valid `[Blending]` / `Enabled` entry, the original 0.11.0 modules fall back to sliders. Leave `Enabled=1` under `[Grandparents]` to keep grandparents available.

The previews above show **Classic**. All four themes are included in each download. Edit `Theme=Classic` under `[UI]` and restart the game to change the look of every Genesis dialog. Theme names are case-insensitive. Missing or unknown values use Classic.

| Section | Key | Default | Effect |
| --- | --- | --- | --- |
| UI | Theme | Classic | Classic, Starship, Clean or Pink |
| Grandparents | Enabled | 1 | 0 disables all grandparent lookups, choices, blends and rolls. |
| Grandparents | Selectable | 1 | 0 hides grandparents in the family lists. The random setting stays independent. |
| Grandparents | IncludeInRandom | 0 | 1 makes eligible grandparents available to automatic groups. |
| Grandparents | ChancePercent | 25 | Total chance per group, shared evenly among available grandparents, from 0 to 100. |
| FaceRegions | SeparateMouthAndCheeks | 1 | 0 links mouth and cheeks. |
| FaceRegions | SeparateEyesAndCheekbones | 1 | 0 links eye shape and cheekbones. |
| Blending | Enabled | **0** | One relative per feature. Set to 1 to enable Face Blend and its options below. |
| Blending | InitialPercentB | 50 | Manual starting share for B from 0 to 100. |
| Blending | MixParentsOnRandom | 1 | Only with Face Blend on. Use 1 to mix both parents on Random or 0 to pick one. |
| Blending | RandomMinPercentB | 1 | Lowest automatic share of parent 2. |
| Blending | RandomMaxPercentB | 99 | Highest automatic share of parent 2. Equal bounds fix the ratio. |
| Dialogs | Gender | 1 | 0 keeps the game’s gender choice without asking. |
| Dialogs | HairColor | 1 | 0 lets the game handle hair inheritance. |
| Dialogs | EyeColor | 1 | 0 lets the game handle eye color. Eye shape is a separate face setting. |
| Dialogs | Skin | 1 | 0 skips the skin slider and the special skin menu. |
| Dialogs | Face | 1 | 0 uses the configured random rules without opening the face page. |

## Development

The UC 0.9.2 grandparent build served as a behavior reference. Its full source was unavailable. The implementation builds on the 0.8.9 source with the family lookup restored and extended to EA / Origin. This version includes Independent Face Inheritance 0.2.1. On startup, each edition verifies the supported game code. Incompatible builds can disable a module or leave only parental options.

The themes use the mod’s own Windows controls and colors. They need no extra UI download. MinHook and HDE notices are embedded in every ASI and included in the source. Font provenance is recorded in `FONT_PROVENANCE.txt`. No game executable, capture or save file is included.

Build with Zig 0.13.0 by running `bash build.sh` in the extracted source directory. The `out` folder contains one directory per edition. See `TESTING.md` for the offline tests, required local reference inputs and gameplay checklist.

## Deutsch

Bei der Geburt kannst du für jedes Baby einzeln festlegen, welche Merkmale es erbt. Für alles, was du dem Spiel überlassen möchtest, wählst du **Zufall**.

<details>
<summary>Vorschau der englischen Dialoge</summary>

<img src="./Genesis-Face-Simple.png" width="600" alt="Gesichtsmerkmale einzeln auswählen">

*Ein Familienmitglied pro Gesichtsmerkmal.*

<img src="./Genesis-Face-Classic.png" width="600" alt="Gesichtszüge zweier Verwandter mischen">

*Optionaler Face Blend mit zwei Verwandten pro Merkmal.*

</details>

- **[Gesicht](#a-face-from-both-sides-of-the-family)** · Wähle für jedes Merkmal ein Eltern- oder Großelternteil. So kann das Baby die Nase der Mutter, den Mund des Vaters und die Wangen der Großmutter erben. Bei einer zufälligen Auswahl kommen standardmäßig nur die Eltern infrage.
- **[Optionaler Face Blend](#optional-face-blend)** · Mit `Enabled=1` unter `[Blending]` kannst du die Gesichtszüge von zwei Verwandten per Schieberegler mischen. Mit `Enabled=0` wählst du wieder eine Person pro Merkmal.
- **[Geschlecht](#gender)** · Behalte die Auswahl des Spiels bei oder ändere sie für das jeweilige Baby.
- **[Haare](#hair-color) und [Augen](#eye-color)** · Wähle je ein Gen von beiden Eltern. Bei gleicher Dominanz kannst du entscheiden, welche Farbe sichtbar wird.
- **[Haut](#skin-color)** · Der Regler wählt den nächstgelegenen verfügbaren Hautton. Vererbbare [Alien- und Sonderhäute](#alien-and-special-skins) stehen gegebenenfalls separat zur Auswahl.

**Installation**

1. Schließe das Spiel. Sichere deine Nachbarschaft und deine persönlichen Einstellungen. Lade die [ZIP für deine Spielversion](#download--windows-x86) herunter. Unterstützt werden die Ultimate Collection und EA App / Origin Legacy. Steam Legacy wird nicht unterstützt.
2. Entferne ältere Genesis-Module sowie separate Kopien von Independent Face Inheritance, BirthChoice und BabyGenderChoice aus dem Ordner des ASI-Loaders.
3. Entpacke alle vier ASI-Dateien und die INI in diesen Ordner. Behalte die Dateinamen bei. Die Dialoge folgen der Spielsprache.

**Update von 0.11.0** · Behalte deine ASIs und setze in `MishkaMidsummer_Genesis.ini` unter `[Blending]` den Wert `Enabled=0`. Starte das Spiel danach neu. Deine übrigen Einstellungen bleiben erhalten.

---

> **AI disclosure** · AI generated all mod-specific code, tests and documentation. Mishka Midsummer designed the concept and specified the features. The third-party library and font are credited separately.
>
> **KI-Hinweis** · Der gesamte mod-spezifische Code, die Tests und die Dokumentation wurden mit KI erstellt. Konzept und Funktionsvorgaben stammen von Mishka Midsummer. Die verwendete Bibliothek und die Schrift sind separat ausgewiesen.
