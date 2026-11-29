# Aura (UE 5.7)

Unreal Engine 5.7 项目：Aura 课程（GAS Top Down RPG）的工程基座 + 课程素材包。

## 环境

- 引擎：**UE 5.7.4**（本机 `D:\game\UE_5.7`）
- 模板：Blank **C++**（未使用 World Partition 模板关卡）
- 插件：`GameplayAbilities`（GAS，5.7 中默认关闭，已在本工程启用）
- 模块依赖：`GameplayAbilities` / `GameplayTags` / `GameplayTasks` + `UMG` / `Slate` / `SlateCore`
  （见 `Source/Aura_new/Aura_new.Build.cs`）

## 内容

- `Content/Assets/`：764 个资产（角色、地牢、特效、敌人、UI、音效、字体、法术）
  来自课程 Startup Project **5.3** 版，已用 5.7 重存（包版本 `1018`）。
- `Content/Maps/StartupMap.umap`：课程使用的基础关卡（普通 Level，非 World Partition）。
  已设为 `GameDefaultMap` / `EditorStartupMap`。

## 渲染设置

与课程 5.1–5.3 环境对齐：`r.Substrate=False`、`r.RayTracing=False`，
`r.DynamicGlobalIlluminationMethod=1`（Lumen）、`r.Shadow.Virtual.Enable=1`（VSM）。

## 构建

```bat
"D:\game\UE_5.7\Engine\Build\BatchFiles\Build.bat" Aura_newEditor Win64 Development -Project="<repo>\Aura_new.uproject"
```

## 本机引擎安装注意事项

- `Engine/Binaries/DotNET/AgentInterface.dll` 原本缺失（`SwarmInterface.Build.cs` 的 RuntimeDependency
  会做存在性检查，缺了 UBT 直接抛 `FilePatternSourceFileMissingException`，任何 C++ 工程都编不了）。
  已从 `Engine/Binaries/Win64/AgentInterface.dll` 补回。
- `Engine/Binaries/DotNET/AutomationTool` 为空目录，**打包（RunUAT）会失败**；
  出包前需在 Epic Launcher 中对 5.7 执行 Verify / 重装。
