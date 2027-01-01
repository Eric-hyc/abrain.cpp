# abrain.cpp — 状态

> 唯一事实来源之一（另一份：docs/LOG.md）。每次会话开始先读本文件 + LOG，再选最小任务。
> 更新：2026-12-31（CI #5 绿，M0 门禁通过）

## 当前目标
M0 边界与脚手架：定义事件/脉冲接口、时间戳、调质广播、记忆读写协议；搭虚拟环境占位；建立 CI 与进度文件。**M0 已通过 CI 门禁。**

## 最终形态（D15）
**最终版是一个大脑**，不是绘画工具。绘画只是众多功能之一（一个执行器/出口）。目标是完整的类脑视听智能体：虚拟眼/耳、丘脑门控、工作记忆、海马记忆、预测世界模型、虚拟调质、交流与绘画共享动作规划、持续学习。

## 里程碑
- [x] M0 边界与脚手架（CI #5 success，76bdfe1f）
- [ ] M1 最小视听闭环（下一个：虚拟视网膜单模块 + 单测）
- [ ] M2 多模态绑定与记忆
- [ ] M3 交流与绘画共享动作规划
- [ ] M4 虚拟调质与持续学习
- [ ] M5 可选扩展

## 任务清单
### M0（已完成）
- [x] docs/STATE.md、docs/LOG.md；docs/event_protocol.md（v0.1）
- [x] .github/workflows/ci.yml：cmake 构建 + ctest + logs 分支兜底 + artifact
- [x] 最小事件总线 + 单测 + smoke（C++20 仅标准库，命名空间 abrain）
- [x] 公开仓 `Eric-hyc/abrain.cpp`；CI #5 success
- [x] 虚拟环境占位模块 sim/env/room.hpp

### 下一步（M1 入口）
1. 虚拟视网膜（中心周边 + 变化才发事件）单模块 + 单测（小 PR）。
2. 之后依次：虚拟耳蜗、丘脑门控、工作记忆、简单动作与环境反馈闭环。

## 已完成
- 2026-12-31：骨架、事件协议、C++20 事件总线、CI（logs 分支兜底）、公开仓、CI #5 绿。

## 进行中
- 无（M0 收尾）。

## 阻塞
- 无。`NeuroCanvas` 旧仓是否删除不影响主线（abrain.cpp 已公开可用）。

## 关键决策
- D1（已被 D5 取代）：曾选 Python；后改 C++20。
- D2：整数 tick 仿真时钟；事件信封必带 tick/source/kind/payload/causal_id。
- D5：C++20、仅标准库；CMake + CTest。
- D9（硬规定）：每累计 2 次工具调用 `sleep 30`（shell 超时 ≥60s）。
- D10：查 CI/仓库用 `curl -4 api.github.com` + python3 解析；日志接口需管理员权限，靠 `logs` 分支兜底；装包先清华源。
- D13/D15：绘画只是众多功能之一；**最终版是一个大脑**。
- D14：CI #1–#4 失败（Release assert 被优化致 unused-but-set），修复后 #5 success。

## 验收标准（M0）
- CI 绿（构建 / 单测 / smoke / artifact）；运行时零大模型调用。已达成。

## 交接摘要（给下一会话）
先读本文件与 docs/LOG.md；M0 已绿，下一步做 M1 第一个小 PR：虚拟视网膜单模块 + 单测。
