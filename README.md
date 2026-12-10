# OptiPatcher
An **ASI Plugin for OptiScaler** for exposing DLSS/DLSS-FG inputs without spoofing in **supported games**.  

> [!NOTE]
> * **For AMD and Intel users!**
> * _Helps Intel Arc users a lot because newer versions of Unreal Engine have issues with spoofing, causing `D3D12 not supported` errors._
> * **OptiPatcher helps avoid performance overhead or crashes/artifacts caused by Dxgi spoofing!**
> * _All patches are made for the **latest game version** at the time of committing! Game updates may cause crashing if patterns get modified._

<div align="center">
  <a href="https://discord.gg/wEyd9w4hG5"><img src="https://img.shields.io/badge/OptiScaler-blue?style=for-the-badge&logo=discord&logoColor=white&logoSize=auto&color=5865F2" alt="Discord invite"></a>
  <a href="https://github.com/optiscaler/OptiPatcher/blob/main/GameSupport.md"><img src="https://img.shields.io/badge/Supported%20games-blue?style=for-the-badge&logo=gitbook&logoColor=white&logoSize=auto" alt="Supported games"></a>
  <a href="https://github.com/optiscaler/OptiPatcher/releases"><img src="https://img.shields.io/badge/Releases-download-green?style=for-the-badge&logo=github&logoSize=auto" alt="Release"></a>
  <a href="https://github.com/optiscaler/OptiPatcher/releases"><img src="https://img.shields.io/github/downloads/optiscaler/optipatcher/total?style=for-the-badge&logo=gitextensions&logoSize=auto&label=Total" alt="Total DL"></a>
  <a href="https://github.com/optiscaler/OptiPatcher/stargazers"><img src="https://img.shields.io/github/stars/optiscaler/optipatcher?style=for-the-badge&logo=githubsponsors&logoColor=white&label=S.T.A.R.S." alt="Stars"></a>
</div>

## Currently supported games
* Check the [Game Support list](GameSupport.md)

## Installation
* Inside the `OptiScaler` folder (where Opti is installed), create a `plugins` subfolder  - `Game_folder\OptiScaler\plugins`
* Put `OptiPatcher.asi` inside the `plugins` folder
* Enable ASI loading from `OptiScaler.ini`

```ini
LoadAsiPlugins=true
```


![OP folder](https://github.com/user-attachments/assets/69f1cf96-9f60-4122-a2ad-160c1bfbc965)

![OP config](https://github.com/user-attachments/assets/0edf4e4c-a4e9-49fa-a4e9-1a032f7f336e)


## Example of a working OptiPatcher
* In **OptiScaler v10**, when OptiPatcher applies properly, the Status section in the bottom left of the menu will have an **(OP) Yes** and **Spoof No** mention
  * _ASI tab will also be shown with listed OptiPatcher.asi as loaded, and Status tab will have a green OptiPatcher dot_

![OP Status](https://github.com/user-attachments/assets/836b7b48-7c5b-4959-bba4-2e5c11ae4d28)

---

* **For older OptiScaler versions** - 0.9 and before
  * Create a `plugins` folder where Opti is installed and put `OptiPatcher.asi` inside it.
  * With OptiScaler **0.7.9 and newer**, when OptiPatcher applies properly, Opti's overlay on the top bar (next to the game title) will have an **(OP)** mention and **Spoof** will say **OFF**
  * _Opti 0.7.8 won't have the OP part in the title, but Spoof will still be OFF_

