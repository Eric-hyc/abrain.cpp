# abrain.cpp

类脑视听创作智能体（原名 NeuroCanvas）—— 可运行的最小闭环，不是大模型自回归。
运行时禁止调用大模型；大模型仅允许离线教师/课程/评价。

状态见 [docs/STATE.md](docs/STATE.md)，日志见 [docs/LOG.md](docs/LOG.md)，
事件/脉冲协议见 [docs/event_protocol.md](docs/event_protocol.md)。

## 结构
- `src/sensory/` 虚拟视网膜/耳蜗、传出、显著性、适应
- `src/core/` 丘脑门控、工作记忆、记忆、预测、调质、动作选择
- `src/effectors/` 语音、绘画
- `sim/env/` 虚拟房间、画布、对话对象
- `tests/` 单元测试与最小闭环 smoke

## 当前状态
M0 脚手架：事件总线 + 协议文档 + CI（C++20，仅标准库）。业务模块从 M1 开始。
