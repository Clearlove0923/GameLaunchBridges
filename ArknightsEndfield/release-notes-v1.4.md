修复 v1.3 在游戏与鹰角启动器同盘、分目录安装时找不到启动器的问题。保留附近查找和官方按钮启用检查，找不到附近入口时读取同盘鹰角启动器注册信息。不支持跨盘，不扫描整个盘符。

1. 先在鹰角启动器完成登录和更新。将 ArknightsEndfieldLaunchBridge_v1.4.exe 放在 Endfield.exe 旁，选择桥接 EXE 启动。
2. 注册信息缺失或存在多个候选时，在桥接 EXE 同级的 ArknightsEndfieldLaunchBridge.ini 的 [Paths] 下设置 LauncherPath，填写 Launcher.exe 完整路径或相对 INI 的路径。含中文请保存为 UTF-16 LE BOM。
3. 可运行 --validate --no-dialog 检查日志中的 game 和 launcher，不会启动游戏。

Windows x64 单文件。72 项原生检查和产物检查通过，已用真实注册记录与模拟本体验证同盘分目录发现。分目录进入游戏、UAC、反作弊、退出、Steam 跟踪及语音未实机复测。1.6.x 按钮日志兼容性未复验，缺少启用记录可能超时，未知 UI 版本拒绝触发。

SHA-256  D2F5016A753698F259EC8631DC93231785E49BFC399E8AFC23227672EF8DF6D0