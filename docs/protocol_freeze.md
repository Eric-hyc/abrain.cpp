# Protocol freeze v1 (M7 exit)

Frozen at M7. Changes after this require a version bump and a migration note.

- Event/pulse: docs/event_protocol.md v0.1 - Event{tick, source, kind,
  payload, causal_id, seq}; integer simulation ticks; prefix subscription.
- Modulation: three independent channels (dopamine RPE, acetylcholine
  attention/novelty, noradrenaline arousal/gain) gating plasticity and
  thresholds only. Social feedback enters as dopamine RPE.
- Memory: episodic / semantic / procedural, isolated; writes audited
  via memory.write. Sleep-only consolidation; never overwrite semantic.
- Action planning: basal-ganglia disinhibition (direct release /
  indirect suppression / hyperdirect brake); one shared planner for
  drawing and speech.
- Roundtable: agents join by id, take turns in order, every turn is a
  `turn` event with agent + action; attribution is self / other / env.
- Environment adapters: info() + describe_self(); self-state travels
  unchanged between studio / room / desktop. No touch/pressure skin.
- Neuron layer: abstracted behind ForwardModel / plasticity interfaces;
  LIF may be replaced by multi-compartment dendritic neurons in M8
  without changing event protocols.

M8-M11 roadmap (experimental tags only, no public release):
M8 bionic multi-compartment neurons + large-scale training stack;
M9 100M->1B->7B+ pretraining; M10 roundtable evolution + continual
learning; M11 self-model and safety research, internal artifacts only.
