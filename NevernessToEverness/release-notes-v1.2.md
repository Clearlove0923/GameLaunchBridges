## 异环桥接器 v1.2

合并 [PR #4](https://github.com/Clearlove0923/GameLaunchBridges/pull/4)，感谢 @yss161 提供日志和修复。

- 官方资源未就绪时，发现本地和远程版本不同会立即请求恢复官方窗口并显示中英文提示，无需等满默认 120 秒。请在官方启动器中手动更新，再启动桥接器。
- 只读取完整日志行，按资源分组采用最新有效版本记录，忽略空本地版本和无效格式。就绪标记齐全时优先正常启动。无法识别更新时保留超时提示。

下载 NevernessToEvernessLaunchBridge_v1.2.exe（Windows x64 单文件），无需改名，放入异环安装目录内。先通过官方启动器登录并完成更新，再双击并接受 UAC。使用 SteamCN-GameLauncher 时请重新选择新版 EXE，Steam 启动项可写为 `"<安装目录>\NevernessToEvernessLaunchBridge_v1.2.exe" %command%`。

已通过 Release 编译及版本解析、窗口恢复、进程接管、路径、日志、图标和单文件回归。判断依据为国服日志，未实机复测本版真实待更新窗口、UAC、登录、语音、反作弊和 Steam 生命周期。外部强制结束桥接器仍可能遗留隐藏窗口。接管运行中的游戏后不强制清理旧启动器。

SHA-256 `470FD6DF9EAB193E69A5124E105B1141A3106525C72EED267B31956AB356BB34`