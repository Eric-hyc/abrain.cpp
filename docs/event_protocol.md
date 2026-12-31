# abrain.cpp 事件 / 脉冲 / 时间戳协议（最小版 v0.1）

> 目的：让所有模块只通过事件通信，不直接互相调用内部状态。
> 运行时禁止调用大模型；本协议不含任何 token/LLM 接口。

## 1. 仿真时钟（时间戳）
- 唯一时钟：`Clock.tick`，单调递增的整数刻度（1 tick = 10 ms 仿真时间，可配置）。
- 禁止业务模块使用墙钟做逻辑；墙钟只允许用于日志/性能统计。
- 所有事件必带 `tick`（发出时刻）。接收方用 `tick` 判定过期与跨模态同步窗口。

## 2. 事件信封 Event
```cpp
// 实现见 src/core/event_bus.hpp（C++20，仅标准库）
struct Event {
    std::int64_t tick;
    std::string source;                      // 如 "retina" / "cochlea"
    std::string kind;                        // 如 "visual.onset" / "audio.onset" / "action.done"
    std::map<std::string, std::string> payload;
    std::string causal_id;                   // 因果链 id：一次刺激/一次动作的链路标识
    std::uint64_t seq = 0;                   // 全局递增序号（总线分配）
};
```
规则：事件不可变；订阅按 `kind` 前缀匹配；总线按 `seq` 顺序投递。

## 3. 脉冲 Pulse（神经元级，M1+ 才用）
- `Pulse(tick, neuron_id, weight)`：仅表示某神经元在某 tick 发放。M0 不实现脉冲网络，脉冲层出现时仍经 Event 总线记录。

## 4. 预测误差 PredictionError
- 高层预测低层时，感官侧只上传误差，不上传原始帧/波形：`kind="error.visual"` / `"error.audio"`，payload 含 predicted/observed/residual/tick。误差 < 阈值时不发事件。

## 5. 调质广播 Neuromodulator
- 全局状态 `NeuromodState(reward, arousal, attention, stability, novelty, completion)`，每 tick 由 `src/core/neuromod.hpp` 更新并广播 `kind="neuromod.tick"`（仅供探针/日志）。调质只做门控，不直接改写记忆内容。

## 6. 记忆读写协议（M0 只定接口，M2 实现）
```cpp
class MemoryStore {
 public:
  virtual void write(const std::string& key, const std::map<std::string, std::string>& value,
                     std::int64_t tick, const std::string& kind) = 0;
  virtual std::optional<std::map<std::string, std::string>> read(const std::string& key) = 0;
  virtual std::vector<std::map<std::string, std::string>> query(
      const std::map<std::string, std::string>& predicate, std::size_t limit = 10) = 0;
};
```
- 写入必带 `tick` 与 `kind`（episodic/semantic/procedural）；每次写入追加 `kind="memory.write"` 审计事件。

## 7. 动作 / 传出 Efference
- 动作经 `kind="action.command"` 发出（action 参数 + causal_id）；执行器回 `kind="action.done"`（同 causal_id），环境反馈再作为感官事件进入（闭环）。

## 8. 命名约定
- 模块名小写下划线；kind 为 `域.子类型`，全小写。感官事件一律带 `saliency`（0..1）与 `predicted`。
