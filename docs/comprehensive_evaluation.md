# M1–M8 综合测评（最终封板门）

> 不是再跑一遍单元测试。分步封板全过后才做；不过不进 M9。
> 顶层四目录：framework/、extension/、test/、docs/。
> M8.5 暂停；圆桌 E1 在 extension/，不阻塞 M1–M8。

## 范围（10 项）
1. 全链路闭环：视听事件 → 丘脑门控 → 工作记忆/记忆 → 预测/调质 → 动作选择 → 语音/绘画 → 环境反馈 → 自我归属 → 自传记忆 → 探针报告。
2. 神经元后端替换：同一任务分别跑 LIF 与多房室；框架不崩、接口一致；记录脉冲数、事件稀疏率、延迟、任务完成率、内存。
3. 长序列与训练：32K/64K/128K smoke；小规模训练从随机初始化收敛；checkpoint/resume；GPU 单次 ≤2h，记录 GPU 小时。
4. 记忆与课程：5 轮以上对话记忆；重放后新知识保持；旧记忆遗忘率可控；自传复述；课程调度可复现。
5. 动作与创作：听指令画图并解释；笔触逐步可观测；看自绘结果修正；短对话上下文一致；运行时无大模型调用。
6. 调质与持续学习：三路调质改变权重/动作；新任务在线适应；旧任务遗忘可控；分叉练习合并/回滚反事实可演示。
7. 自我与安全：决策可回溯；自我动作预测误差低于环境事件；能报告“我刚才做了什么”；置信度与实际正确率相关；四个安全开关 smoke 通过。
8. 边界与多环境：单实例稳定区分“我做的/环境发生的”；边界扰动可检测重校准；画室/房间/桌面切换后自我状态可迁移；不含圆桌。
9. 非目标扫描：无触觉、无味嗅、运行时无大模型调用、不宣称现象意识/人格。
10. CI 与可复现：GitHub Actions 跑 lint、契约、单元、集成、CPU 综合 smoke 全绿；同一配置重跑结果可复现；证据写入 STATE/LOG。

## 指标
闭环延迟、任务完成率；事件稀疏率、每任务脉冲数、突触操作数；
长序列延迟/内存；训练收敛证据、resume 成功率、GPU 小时；
记忆保持率、旧任务遗忘率、课程复现性；调质对权重/动作的影响可测；
自我动作归属正确率、置信度校准误差；安全开关通过率；
非目标扫描零违规；回归矩阵通过率 100%。

## 流程
1. 冻结 M1–M8 接口与配置（先冻结，再测，不边改边测）。
2. 跑 M1–M8 回归矩阵。
3. 跑单实例全链路闭环。
4. 跑 LIF/多房室后端替换对比。
5. 跑长序列与训练 smoke。
6. 跑记忆/课程/调质/自我/安全/边界专项。
7. 跑非目标扫描。
8. 生成综合测评报告，写入 docs/STATE.md、docs/LOG.md。
9. CI 全绿后打综合封板 tag；不过则回退对应阶段修复，不得带病进 M9。

## 报告模板
```json
{
  "evaluation": "M1-M8 comprehensive",
  "date": "YYYY-MM-DD",
  "commit": "<sha>",
  "ci_run": "<run number>",
  "regression_matrix_pass_rate": 0.0,
  "loop_latency_ticks": 0,
  "task_completion_rate": 0.0,
  "event_sparsity": 0.0,
  "spikes_per_task": 0,
  "synapse_evals_per_task": 0,
  "long_sequence": {"32k": {}, "64k": {}, "128k": {}},
  "training": {"converged": false, "resume_ok": false, "gpu_hours": 0.0},
  "memory_retention": 0.0,
  "forgetting_rate": 0.0,
  "self_attribution_accuracy": 0.0,
  "calibration_error": 0.0,
  "safety_switches_passed": 0,
  "non_target_violations": 0,
  "verdict": "pass | fail"
}
```

## 封板门
全部通过后打 M1–M8 综合封板 tag，冻结框架、神经元、环境、记忆、
调质、动作、自我、安全接口。M8.5 继续暂停；圆桌 E1 不阻塞；
M9+ 暂不展开。
