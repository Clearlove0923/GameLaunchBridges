#include "../src/main.cpp"

int wmain(int argc, wchar_t** argv) {
    if (argc == 3) {
        InstanceLock lock(ExecutablePath().parent_path());
        HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, argv[2]);
        if (!ready || !lock.acquired()) return 10;
        SetEvent(ready);
        CloseHandle(ready);
        Sleep(INFINITE);
        return 0;
    }
    Logger log;
    const auto root = ExecutablePath().parent_path();
    const std::wstring eventName = L"Local\\NTE-Restart-Test-" + std::to_wstring(GetCurrentProcessId());
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, eventName.c_str());
    if (!ready) return 11;
    auto child = StartProcess(ExecutablePath(), L"--hold " + eventName, root, true);
    if (WaitForSingleObject(ready, 5000) != WAIT_OBJECT_0) {
        TerminateProcess(child.process, 1); CloseHandle(ready); return 12;
    }
    {
        InstanceLock takeover(root, &log);
        if (!takeover.acquired() || WaitForSingleObject(child.process, 0) != WAIT_OBJECT_0) return 13;
    }
    CloseHandle(ready);
    WNDCLASSW wc{};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"RecoveryTestQWindowOwnDC";
    if (!RegisterClassW(&wc)) return 1;
    HWND window = CreateWindowW(wc.lpszClassName, L"Launcher recovery fixture", WS_OVERLAPPEDWINDOW,
        0, 0, 640, 480, nullptr, nullptr, wc.hInstance, nullptr);
    if (!window) return 2;
    // Both newly created and attached launchers use the same PID-bound recovery.
    for (int run = 0; run < 2; ++run) {
        ShowWindow(window, SW_HIDE);
        try {
            LauncherFailureRecovery recovery(GetCurrentProcessId(), log);
            WindowSuppressor suppressor(window, true);
            throw BridgeError(8, "Timed out waiting for the official resource check");
        } catch (const BridgeError&) {}
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (!IsWindowVisible(window)) return 3;
        Sleep(80);
        if (!IsWindowVisible(window)) return 4;
    }
    ShowWindow(window, SW_HIDE);
    { LauncherFailureRecovery recovery(GetCurrentProcessId(), log); }
    if (IsWindowVisible(window)) return 5; // Successful lifecycle must not restore.
    DestroyWindow(window);
    if (ChineseErrorHint("Timed out waiting for the official resource check").find(L"更新") == std::wstring::npos) return 6;
    if (ChineseErrorHint("Another bridge instance is already running for this installation").find(L"重复双击") == std::wstring::npos) return 7;
    if (ChineseErrorHint("Unable to write log file").find(L"日志写入失败") == std::wstring::npos) return 8;
    if (ChineseErrorHint("The game process did not appear after triggering the official launcher").find(L"登录") == std::wstring::npos) return 9;
    if (ChineseErrorHint("Game update is pending (1.6.7 -> 1.6.8); update in the official launcher and retry").find(L"更新") == std::wstring::npos) return 14;
    std::wstring localVersion, remoteVersion;
    if (!FindPendingUpdate("15:07:37.842 [37500]: [DEBUG] [GameClientAgent::patcherVersionInfoGetted]  [fhd]1.6.7 --> 1.6.8  \r\n", localVersion, remoteVersion) ||
        localVersion != L"1.6.7" || remoteVersion != L"1.6.8") return 15;
    if (FindPendingUpdate("15:16:41.260 [25440]: [DEBUG] [GameClientAgent::patcherVersionInfoGetted]  [fhd]1.6.8 --> 1.6.8  \r\n", localVersion, remoteVersion)) return 16;
    if (FindPendingUpdate("15:16:43.870 [25440]: [DEBUG] [GameClientAgent::patcherVersionInfoGetted]  [hd] --> 1.6.5  \r\n", localVersion, remoteVersion)) return 17;
    if (!FindPendingUpdate("[GameClientAgent::patcherVersionInfoGetted]  [hd] --> 1.6.5  \r\n[GameClientAgent::patcherVersionInfoGetted]  [fhd]1.6.7 --> 1.6.8  \r\n", localVersion, remoteVersion) ||
        localVersion != L"1.6.7" || remoteVersion != L"1.6.8") return 18;
    {
        const fs::path logPath = fs::temp_directory_path() / (L"nte-update-detection-" + std::to_wstring(GetCurrentProcessId()) + L".log");
        const std::string header = "15:07:35.081 [37500]: [DEBUG] ============================= Log Init (2026-12-19, TickCount=1, pid=4321) =============================\r\n"
            "15:07:35.145 [37500]: [DEBUG] ARGS : C:\\Game\\NTEGame.exe /launcher /directly\r\n";
        const std::string readyMarkers = "15:07:38.884 [37500]: [DEBUG] [GameClientAgent::_setLocalResChecked] 0->1  [fhd]\r\n"
            "15:07:38.900 [37500]: [DEBUG] [GameClientAgent::onGameElementUpdateFinished] all ready, wait for start game  [fhd]\r\n";
        const std::string pendingUpdate = "15:07:37.842 [37500]: [DEBUG] [GameClientAgent::patcherVersionInfoGetted]  [fhd]1.6.7 --> 1.6.8  \r\n";
        Configuration config;
        std::wstring state, local, remote;
        {
            std::ofstream stream(logPath, std::ios::binary | std::ios::trunc);
            stream << header << "15:07:37.884 [37500]: [DEBUG] [GameClientAgent::_setLocalResChecked] 0->1  [fhd]\r\n" << pendingUpdate;
        }
        if (CurrentSessionStatus(logPath, 4321, config, state, local, remote) != ResourceStatus::UpdatePending || local != L"1.6.7" || remote != L"1.6.8") return 19;
        {
            std::ofstream stream(logPath, std::ios::binary | std::ios::trunc);
            stream << header << "15:16:41.260 [25440]: [DEBUG] [GameClientAgent::patcherVersionInfoGetted]  [fhd]1.6.8 --> 1.6.8  \r\n"
                "15:16:43.870 [25440]: [DEBUG] [GameClientAgent::patcherVersionInfoGetted]  [hd] --> 1.6.5  \r\n" << readyMarkers;
        }
        if (CurrentSessionStatus(logPath, 4321, config, state, local, remote) != ResourceStatus::Ready) return 20;
        const std::string equal = "[GameClientAgent::patcherVersionInfoGetted] [fhd]1.6.8 --> 1.6.8\r\n";
        if (FindPendingUpdate(pendingUpdate + equal, local, remote)) return 21;
        if (FindPendingUpdate("[patcherVersionInfoGetted] 1.6.8 --> 1.6", local, remote)) return 22;
        if (FindPendingUpdate("[patcherVersionInfoGetted] 1.6.8 --> invalid\n", local, remote)) return 23;
        if (!FindPendingUpdate("[patcherVersionInfoGetted] 1.4.10 --> 1.4.15\n", local, remote)) return 24;
        if (!FindPendingUpdate(pendingUpdate + "[patcherVersionInfoGetted] [hd]1.6.5 --> 1.6.5\n", local, remote)) return 25;
        {
            std::ofstream stream(logPath, std::ios::binary | std::ios::trunc);
            stream << header << pendingUpdate << readyMarkers;
        }
        if (CurrentSessionStatus(logPath, 4321, config, state, local, remote) != ResourceStatus::Ready) return 26;
        std::error_code removeError;
        fs::remove(logPath, removeError);
    }
    return 0;
}
