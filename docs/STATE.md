# abrain.cpp — 状态

> 唯一事实来源之一（另一份：docs/LOG.md）。每次会话开始先读本文件 + LOG，再选最小任务。
> 更新：2026-12-31（M1–M8 完成，综合测评待做）

## 当前目标
M1–M8 已全部完成（最新 CI #43 绿）。下一步：M1–M8 综合测评（docs/comprehensive_evaluation.md），通过后打综合封板 tag；M9+ 暂不展开。

## 顶层结构（重写目标，迁移未做）
顶层只设四个目录：`framework/`（运行时框架，神经元为其内可替换子模块）、`extension/`（后置扩展：圆桌 E1）、`test/`（契约/单元/集成/验收）、`docs/`（STATE/LOG 事实来源 + SIM_SPEC 占位，M9+ 再填）。sim 暂不建目录。现有 src/、tests/、sim/ 迁移留下一轮单独做。

## 里程碑
- [x] M0 边界与脚手架（完成，CI #5 绿）
- [x] M1 最小视听闭环（完成：视网膜/耳蜗/丘脑门控/工作记忆/动作选择/闭环集成测试，CI #14 success 3a0372ff）
- [x] M2 多模态绑定与记忆（完成：记忆三类/视听绑定/重放巩固/音视频接口预留，CI #15 success e2dec885）
- [x] M3 交流与绘画共享动作规划（完成：基底节三通路/绘画/语音/共享规划/对话上下文，CI #23 success f2658c39）
- [x] M4 虚拟调质与持续学习（完成：调质门控持续学习/睡眠巩固/分叉回滚，CI #24 success 7b69a0da）
- [x] M5 自我观测与安全底座（完成：探针/安全开关/自我模型 v0/元认知校准，CI #26 success f8ef694a）
- [x] M6 自传记忆与持续自我学习（完成：自传/自生成课程/目标自监控，CI #32 success cb582a7c）
- [x] M7 自我/环境边界与多智能体自我（完成：圆桌最小版/他者模型/多环境适配/协议冻结 v1，CI #34 success 050a0ba8；tag exp-m7-roundtable 待手动打）
- [x] M8 仿生神经元+训练栈（完成：多房室神经元/线性骨干/训练栈/自监督目标，CI #38 success 539aa44b；tag exp-m8-scale 待手动打）
- [ ] M8.5 Radeon Cloud Notebook 模板（暂停；templates/radeon_cloud 已建但不进封板，CI #43 绿）
- [ ] M1–M8 综合测评（未开始；清单见 docs/comprehensive_evaluation.md）
- [ ] M9 十亿级预训练（未开始）
- [ ] M10 圆桌演化+持续学习（未开始）
- [ ] M11 自我模型与安全研究（未开始，不发布）

## 关键决策（摘要）
- D2：整数 tick 仿真时钟；事件信封必带 tick/source/kind/payload/causal_id。
- D5/D17：C++23、仅标准库；测试用 std::println；CI 为唯一编译门禁。
- D9/D16：每 2 次工具调用 sleep 30、回答前 sleep 25（硬规定，未变）。
- D10：查 CI 用 curl -4 api.github.com + python3 解析；失败读 logs 分支。
- D13/D15/D18：最终版是一个大脑，绘画只是其中一个功能；机制复刻真人脑，运行时不用神经网络/大模型。
- D19：M8.5 暂停；顶层目标四目录（迁移未做）；综合测评是测试不是重写。

## 交接摘要（给下一会话）
先读本文件与 docs/LOG.md；确认 CI #43 基线；下一步做 M1–M8 综合测评（先冻结接口，再跑回归矩阵），不要边改边测。
