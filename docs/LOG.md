# abrain.cpp 执行日志

> 规则：每次新任务先在此记录目标/验收/计划；**每累计 2 次工具调用执行一次 `sleep 30`（硬规定，sleep 不计入）**。
> 事实来源：docs/STATE.md + 本文件。禁止靠聊天记忆编造上下文。

## 会话 1 — 2026-12-31（M0 脚手架，Python 初版）
- 目标：建骨架、STATE/LOG、事件协议、CI、最小 smoke。执行：工作区为空（无 git）；建目录与文档；本地无 python3/git，未做本地验证。

## 会话 2 — 2026-12-31（Python → C++20）
- 目标：改 C++20 仅标准库。执行：event_bus.hpp、test_event_bus.cpp、smoke_minimal_loop.cpp、CMakeLists.txt、CI（cmake/ctest）；删除 Python 文件；协议示例改 C++。

## 会话 3 — 2026-12-31（GitHub MCP 试用 / 建仓推送）
- get_me 成功（Eric-hyc）；建 NeuroCanvas 仓后改名 abrain.cpp 并推送（首提交 2d3d82f，命名空间 abrain）。MCP 无 Actions 查询工具。

## 会话 4 — 2026-12-31（curl 查 CI / 装工具 / sleep 30）
- 清华源 HTTPS 无证书失败、HTTP 版缺 arm64 main 包；回退官方 ports.ubuntu.com 装好 curl 8.5 + Python 3.12.3。匿名查 abrain.cpp Actions 404（私有仓）；rate_limit 59/60。D9/D10 已同步推送（18a5782）。

## 会话 5 — 2026-12-31（公开重建，未完成）
- 匿名查仓库仍 404；MCP 公开重建失败 `name already exists`——MCP 无删仓/改可见性接口。

## 会话 6 — 2026-12-31（都删，未完成）
- 用户指示 abrain.cpp 与 NeuroCanvas 都删。复查两者仍存在且均为私有，待用户网页手动删除。

## 会话 7 — 2026-12-31（CI 日志兜底 + 修复 + 绿）
- 目标：本地不编、靠日志查 CI；修复 Build 失败。执行：CI 加 logs 分支兜底（22d88017，run #4 失败后日志推至 logs 分支）；经公开 API 读 run-4/build.log，定位 `threw` unused-but-set（Release assert 被优化）。改测试为显式检查（76bdfe1f）→ **CI #5 completed success**。用户重申：最终版是一个大脑，绘画只是其中一个小功能（D15）。
