# abrain.cpp — 状态

> 唯一事实来源之一（另一份：docs/LOG.md）。每次会话开始先读本文件 + LOG，再选最小任务。
> 更新：2026-12-31（M0 脚手架已推送至 Eric-hyc/abrain.cpp）

## 当前目标
M0 边界与脚手架：定义事件/脉冲接口、时间戳、调质广播、记忆读写协议；搭虚拟环境占位；建立 CI 与进度文件。

## 里程碑
- [ ] M0 边界与脚手架（进行中）
- [ ] M1 最小视听闭环
- [ ] M2 多模态绑定与记忆
- [ ] M3 交流与绘画共享动作规划
- [ ] M4 虚拟调质与持续学习
- [ ] M5 可选扩展

## 任务清单
### M0
- [x] docs/STATE.md、docs/LOG.md 骨架
- [x] docs/event_protocol.md：事件/脉冲/时间戳/调质/记忆协议（最小版）
- [x] .github/workflows/ci.yml：构建 + 单测 + smoke + artifact
- [x] 最小事件总线 + 单测 + smoke（C++20 仅标准库，命名空间 abrain）
- [x] 推送到 GitHub：`Eric-hyc/abrain.cpp` main，首提交 `2d3d82f`。原仓 `Eric-hyc/NeuroCanvas` 已建未推，废弃待手动删除（MCP 无删仓接口）。
- [ ] CI 绿：匿名 curl 查 Actions 对私有仓返回 404，MCP 也无 Actions 接口；需用户公开仓库或提供 Token，或在 Actions 页核验。
- [x] 虚拟环境占位模块（sim/env/room.hpp 接口占位；画布/对话对象留 M1）

### 下一步
1. 确认 CI 绿（公开仓 / Token / Actions 页）→ M0 收尾。
2. M1 第一个小 PR：虚拟视网膜（中心周边 + 变化才发事件）单模块 + 单测。

## 已完成
- 2026-12-31：骨架、事件协议、最小事件总线与测试、CI、Python→C++ 迁移、改名 abrain.cpp 并推送；沙箱装好 curl+python3 并实测 API。

## 进行中
- M0 脚手架（待 CI 验证）。

## 阻塞
- CI 状态：私有仓匿名 API 404，MCP 无 Actions 接口。需公开仓或 Token。
- 本地 proot 无 git/g++/cmake：本地只编辑/轻量静态检查，CI 为唯一门禁。
- 原仓 NeuroCanvas 删除：MCP 无删仓接口，待用户手动删除。

## 关键决策
- D1（已被 D5 取代）：曾选 Python 3.11+；后改 C++。
- D2：时间戳用整数 tick（仿真时钟），不直接用墙钟；事件信封必带 `tick`、`source`、`kind`、`payload`、`causal_id`。
- D3：无 GitHub 权限时先本地交付 + 提交说明，不假装已推送。
- D4（已被 D7/D8/D9 取代）：曾删除固定 sleep 节流。
- D5：运行时语言 C++20、仅标准库；CMake + CTest，CI 用 g++/cmake。
- D7（已被 D8 调整）：每累计 3 次 `sleep 20`。
- D8（已被 D9 调整）：每累计 2 次 `sleep 20`。项目改名 `abrain.cpp`。
- D9（硬规定）：**每累计 2 次工具调用执行一次 `sleep 30`**（sleep 不计入计数，shell 超时须 ≥60s），不得省略。
- D10：沙箱查 CI/仓库用 `curl -4` 调 `api.github.com` + `python3` 解析 JSON（无 jq）；raw.githubusercontent.com/Google 域名不通；步骤日志需管理员权限，靠 `logs` 分支兜底。装包先换清华源（arm64 main 缺失时回退官方 ports.ubuntu.com，HTTP 优先）。匿名 API 限额 60/h；私有仓匿名查 Actions 返回 404。

## 验收标准（M0）
- CI 绿（构建 / 单测 / smoke / artifact）；运行时零大模型调用。

## 待用户提供信息
1. CI 结果：公开 `abrain.cpp`、提供 Token（走 Secrets，不写进仓库），或贴 Actions 日志。
2. 确认手动删除 `Eric-hyc/NeuroCanvas`。

## 交接摘要（给下一会话）
先读本文件与 docs/LOG.md；确认 CI 绿后进 M1（虚拟视网膜单模块 + 单测），CI 绿前不进 M1 业务代码。
