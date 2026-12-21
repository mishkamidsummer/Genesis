# Genesis

**Mishka Midsummer · The Sims 2 · v0.11.0**  
**Programming languages** · [C (C11)](./independent_face.c) and inline x86 assembly for the ASI modules · Python for tests and tooling · Bash for builds

[English](#english) · [Deutsch](#deutsch)

## English

**Install only the ASIs you want.** Each of the four modules works on its own. You can combine them and use one shared `MishkaMidsummer_Genesis.ini`.

Choose what each baby inherits. At birth, the enabled dialogs appear in this order.

[1. Gender](#gender) → [2. Hair color](#hair-color) → [3. Eye color](#eye-color) → [4. Skin tone](#skin-color) → [5. Facial features](#a-face-from-both-sides-of-the-family)

[Choose your modules](#choices-at-birth) · [Installation](#installation) · [INI settings](#english-ini-reference)

### Download · Windows x86

| Game edition | Executable version | Installation ZIP |
| --- | --- | --- |
| Ultimate Collection | 1.17.0.66 | **[Download UC](https://github.com/mishkamidsummer/Genesis/releases/download/v0.11.0-ini1/Genesis-0.11.0-UC.zip)** |
| EA App / Origin Legacy | 1.18.0.189 | **[Download EA / Origin Legacy](https://github.com/mishkamidsummer/Genesis/releases/download/v0.11.0-ini1/Genesis-0.11.0-EA-Legacy.zip)** |

**Already using 0.11.0?** Keep the modules you use. This update only changes the default face menu. For one relative per feature, set `Enabled=0` under `[Blending]` in your existing INI and restart the game.

**Steam Legacy is unsupported.** Pick one ZIP. GitHub’s automatic “Source code” archives are for development.

[Release notes](https://github.com/mishkamidsummer/Genesis/releases/tag/v0.11.0-ini1) · [English INI](./MishkaMidsummer_Genesis.ini) · [Source and offline tests](./Genesis-0.11.0-Source.zip) · [SHA-256](./SHA256SUMS.txt)

**Compatibility** · Mishka Midsummer has confirmed the mod in game. The updated INI was checked offline with both editions. Back up your neighborhood before installing a new version.

## Choices at birth

Choose the files for the features you want. Genesis skips disabled dialogs and can skip a choice when the result is already fixed.

| Look for this name in the ASI filename | In the game |
| --- | --- |
| `GenderChoice` | **1. Gender** · Keep or change the game’s choice for each baby. |
| `ColorChoice` | **2. Hair color → 3. Eye color → 4. Skin tone** · One ASI with three separately configurable dialogs. |
| `FacialCustomization` | **5. Facial features** · Choose a relative for each feature or use [Optional Face Blend](#optional-face-blend). |
| `IndependentFaceInheritance` | **Automatic, no dialog** · Roll cheeks separately from the mouth and cheekbones separately from eye shape, including in Create a Sim. |

**Just the face menu?** Install `FacialCustomization` with the shared INI. The other three ASIs are optional.

**Just eye color?** Install `ColorChoice` with the INI. Under `[Dialogs]`, set `HairColor=0`, `EyeColor=1` and `Skin=0`.

*All previews show the default Classic UI. They use the compiled dialogs with a fictional family and example genetic values. The game language, Windows settings and installed custom content can change what you see.*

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

If the baby can inherit a special skin, **Skin Selection** may appear first. Otherwise, Genesis opens the range slider directly when there’s a choice to make.

### Alien and special skins

A parent can pass on a special skin even when they have a different visible skin.

![Classic Skin Selection menu with Skin Range, Alien or Special Skin, and Random](./Genesis-Skin-Selection.png)

- **Skin Range** opens the numeric slider when a range is available.
- **Alien / Special Skin** lists installed special skins found in the parents’ genes, including carried genes. Pick one and click **Apply** to use that texture.
- **Random** leaves the choice automatic and skips the follow-up windows.

<details><summary>Example · Identifying a special skin and configuring geneticized alien skins</summary>

![Classic special skin list showing a fictional Moonstone skin and its identifier](./Genesis-Skin-Special.png)

The identifier in brackets distinguishes skins with similar names. Moonstone and its identifier are fictional examples. If both parents have special skins with no numeric range, the menu omits **Skin Range**. A fixed outcome can skip the menu entirely.

Genesis treats skins with a genetic value of zero or less as special. For a custom alien skin with a positive value, create or edit the optional `MishkaMidsummer_GenesisSkins.ini` beside the ASIs. Under `[AlienSkins]`, enter the skin’s own 36-character GUID followed by `=1` on its own line. Restart the game. This only changes how Genesis classifies that skin. A parent must still carry it.

</details>

### Skin range

Move the slider between the lowest and highest eligible genetic skin values. **Apply** uses the closest available skin. The slider selects an installed texture without blending two skins. Several positions can produce the same result. Custom skins with suitable genetic values can also appear in the range.

![Classic skin slider with a target of 0.58, a nearest available value of 0.5 and one closest skin](./Genesis-Skin.png)

| Readout | Meaning in this example |
| --- | --- |
| **Target genetic skin value** | The slider is at 60% of the range from 0.1 to 0.9, giving a target of **0.58**. |
| **Nearest available skin value** | The closest eligible skin has a value of **0.5**. This is the skin **Apply** selects. |
| **Equally close skins** | **1** means there is a single closest match. With several matches, Genesis keeps the game’s original pick if it is among them. Otherwise it uses the existing roll to break the tie. |

**Random** or **X** leaves the skin choice automatic. Parents who share the same skin skip the range slider. If only one parent supplies a usable numeric value, the target can be fixed to that value.

## A face from both sides of the family

**The default face menu has one list per feature.** Choose a parent or grandparent, or leave the choice to the game. Open the list next to **Nose**, choose a name and repeat for any other features you want to decide. Click **Confirm** to keep your choices. There are no percentages to set.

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

### Optional Face Blend

Face Blend is an alternative layout for the same face dialog. Use the slider to combine two relatives’ features. To enable it, change `Enabled=0` to `Enabled=1` under `[Blending]` and restart the game. The other settings in that section only apply while Face Blend is on.

![Classic Face Blend menu with a nose from Mia and Leo and cheeks from Ben and Lia](./Genesis-Face-Classic.png)

Choose a relative in **Source A**. Leave **Source B** at **No blend** to keep that feature from A alone. To combine two relatives, choose a different name in B and drag the slider. The example uses **75% Mia and 25% Leo** for the nose and equal shares of Ben and Lia for the cheeks. Two parents, a parent and a grandparent, or two grandparents can contribute to one feature.

**Random** now mixes both parents when `MixParentsOnRandom=1`. Each independent row draws a share from 1% to 99% for parent 2. Set both random bounds to `50` for equal shares. To keep the sliders and have **Random** choose just one parent, set `MixParentsOnRandom=0`. A successful grandparent roll always uses one grandparent.

Genesis combines the 3D coordinates before the game weights each region. Percentages update as you drag. There is no live 3D preview. The relatives’ faces stay unchanged.

### Independent Face Inheritance

**This optional ASI runs in the background.** It can roll cheeks and cheekbones independently at birth and in supported two-parent Create a Sim sessions. It works on its own. If you also install `FacialCustomization`, your choices in the face dialog take priority.

By default, the face dialog has separate lists for mouth and cheeks, and for eye shape and cheekbones. To make either pair share one choice and one random roll, set its switch to `0` under `[FaceRegions]`.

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

The same two switches apply to automatic inheritance in Create a Sim. Grandparent selection and Face Blend are available at birth only. They do not edit existing Sims.

## Installation

1. Close the game and back up your neighborhood and custom settings. Download the ZIP for your edition. You need a working ASI loader.
2. Open the ZIP and copy **only your chosen ASIs** and **one** `MishkaMidsummer_Genesis.ini` into your ASI loader’s folder. Keep the filenames unchanged. If you already have this INI, keep your settings. An existing `MishkaMidsummer_GenesisSkins.ini` can stay.
3. When updating, remove old Genesis modules you no longer want and avoid duplicate copies. Use only one copy of Independent Face Inheritance. If you install `GenderChoice`, remove any separate BirthChoice or BabyGenderChoice ASI. Remove old diagnostic ASIs.
4. Start the game. Dialogs follow the game language in English or German. Restart the game after changing the INI.

## English INI reference

Each setting applies only when its module is installed. Defaults below refer to the **included INI**. Keep it beside the ASIs. Without a valid `[Blending]` / `Enabled` entry, the original 0.11.0 modules fall back to sliders. Leave `Enabled=1` under `[Grandparents]` to keep grandparents available.

<details>
<summary>Choose a theme</summary>

The previews above show **Classic**. All four themes are included in each download. Edit `Theme=Classic` under `[UI]` and restart the game to change the look of every Genesis dialog. Theme names are case-insensitive. Missing or unknown values use Classic.

</details>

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

**Du musst nicht alle vier ASI-Dateien installieren.** Jedes Modul funktioniert einzeln. Du kannst die Module frei kombinieren. Für alle zusammen genügt eine `MishkaMidsummer_Genesis.ini`.

Bei der Geburt erscheinen die Dialoge für jedes Baby in dieser Reihenfolge. Deaktivierte Dialoge entfallen. Steht das Ergebnis schon fest, kann das Spiel die entsprechende Auswahl überspringen.

[1. Geschlecht](#gender) → [2. Haarfarbe](#hair-color) → [3. Augenfarbe](#eye-color) → [4. Hautton](#skin-color) → [5. Gesichtszüge](#a-face-from-both-sides-of-the-family)

| Name in der ASI-Datei | Funktion im Spiel |
| --- | --- |
| `GenderChoice` | **1. Geschlecht** · Behalte die Auswahl des Spiels bei oder ändere sie für jedes Baby einzeln. |
| `ColorChoice` | **2. Haarfarbe → 3. Augenfarbe → 4. Hautton** · Eine ASI mit drei einzeln einstellbaren Dialogen. |
| `FacialCustomization` | **5. Gesichtszüge** · Wähle für jedes Merkmal eine Person aus der Familie oder mische die Merkmale zweier Verwandter mit [Face Blend](#optional-face-blend). |
| `IndependentFaceInheritance` | **Automatisch, ohne Fenster** · Wangen werden unabhängig vom Mund vererbt, Wangenknochen unabhängig von der Augenform. Das gilt auch im CAS. |

**Nur die Gesichtsauswahl?** Dafür reichen `FacialCustomization` und die gemeinsame INI.

**Nur die Augenfarbe?** Installiere `ColorChoice` mit der INI. Setze unter `[Dialogs]` die Werte `HairColor=0`, `EyeColor=1` und `Skin=0`.

### So läuft die Auswahl bei der Geburt ab

1. **Geschlecht** · Behalte die Auswahl des Spiels bei oder ändere sie. Bei Zwillingen entscheidest du für jedes Baby einzeln.
2. **Haarfarbe** · Wähle von jedem Elternteil ein Gen. Bei gleicher Dominanz kannst du entscheiden, welche Haarfarbe sichtbar wird.
3. **Augenfarbe** · Hier wählst du ebenfalls je ein Gen pro Elternteil. Die Augenform folgt erst bei den Gesichtszügen.
4. **Hautton** · Wenn [Alien- oder Sonderhäute](#alien-and-special-skins) vererbt werden können, erscheint gegebenenfalls zuerst ein Auswahlmenü. Der Regler wählt den verfügbaren Hautton, der deinem Zielwert am nächsten liegt.
5. **Gesichtszüge** · Das Baby kann die Nase der Mutter, den Mund des Vaters und die Wangen der Großmutter erben. Bei **Zufall** wählt das Spiel standardmäßig ein Elternteil pro Merkmal aus.

**Optionaler Face Blend** · Mit `Enabled=1` unter `[Blending]` kannst du im selben Gesichtsdialog die Merkmale zweier Verwandter per Schieberegler mischen. Mit `Enabled=0` wählst du wieder eine Person pro Merkmal.

<details>
<summary>Vorschau der englischen Dialoge in Spielreihenfolge</summary>

<img src="./Genesis-Gender.png" width="600" alt="Geschlecht beibehalten oder ändern">

*1. Geschlecht.*

<img src="./Genesis-Hair.png" width="600" alt="Haargene beider Eltern auswählen">

*2. Haarfarbe.*

<img src="./Genesis-Eyes.png" width="600" alt="Vererbte und sichtbare Augenfarbe wählen">

*3. Augenfarbe.*

<img src="./Genesis-Skin.png" width="600" alt="Hautton innerhalb der verfügbaren Spanne wählen">

*4. Hautton.*

<img src="./Genesis-Face-Simple.png" width="600" alt="Gesichtsmerkmale einzeln auswählen">

*5. Ein Familienmitglied pro Gesichtsmerkmal.*

<img src="./Genesis-Face-Classic.png" width="600" alt="Gesichtszüge zweier Verwandter mischen">

*Optionaler Face Blend mit zwei Verwandten pro Merkmal.*

</details>

### Installation unter Windows

1. Schließe das Spiel. Sichere deine Nachbarschaft und deine persönlichen Einstellungen. Lade die [ZIP für deine Spielversion](#download--windows-x86) herunter. Unterstützt werden die Ultimate Collection und EA App / Origin Legacy. Steam Legacy wird nicht unterstützt.
2. Kopiere **nur die gewünschten ASI-Dateien** und **eine** `MishkaMidsummer_Genesis.ini` in den Ordner deines ASI-Loaders. Behalte die Dateinamen bei. Wenn du bereits eine eigene INI nutzt, kannst du sie weiterverwenden.
3. Entferne beim Update alte oder doppelte Module und Diagnoseversionen. Achte auf eine einzige Kopie von Independent Face Inheritance. Falls du `GenderChoice` installierst, entferne separate Kopien von BirthChoice oder BabyGenderChoice.
4. Die Dialoge folgen der Spielsprache. Starte das Spiel nach Änderungen an der INI neu.

**Update von 0.11.0** · Behalte die ASIs, die du nutzt. Für die einfache Gesichtsauswahl setze in deiner bisherigen INI unter `[Blending]` den Wert `Enabled=0`. Deine übrigen Einstellungen bleiben erhalten.

---

> **AI disclosure** · AI generated all mod-specific code, tests and documentation. Mishka Midsummer designed the concept and specified the features. The third-party library and font are credited separately.
>
> **KI-Hinweis** · Der gesamte mod-spezifische Code, die Tests und die Dokumentation wurden mit KI erstellt. Konzept und Funktionsvorgaben stammen von Mishka Midsummer. Die verwendete Bibliothek und die Schrift sind separat ausgewiesen.
