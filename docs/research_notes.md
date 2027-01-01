# Research notes -> engineering mapping (user-provided, 8 topics)

1. Hippocampal replay / SWR: priority-biased (novelty/saliency), compressed time,
   hippocampus -> cortex directed broadcast. -> hippocampus.hpp; priority scheduler next.
2. Systems consolidation: fast hippocampal index + slow cortical schema;
   schema match accelerates consolidation. -> memory_store.hpp + hippocampus.hpp.
3. Thalamic gating: reticular-nucleus local competition + top-down bias +
   burst veto / refractory period (hard suppression). -> thalamus_gate.hpp next.
4. Basal ganglia: disinhibition. Direct (release), indirect (suppress rivals),
   hyperdirect (fast global brake). -> action_selection.hpp next.
5. STDP / three-factor: eligibility trace x modulatory signal, from day one.
   -> plasticity.hpp.
6. Cerebellum forward model: efference copy + state -> predicted sensory
   consequence; local error correction. -> cerebellum.hpp.
7. Neuromodulation: three independent channels (dopamine RPE, acetylcholine
   attention/novelty, noradrenaline arousal/gain). -> modulation.hpp.
8. Predictive processing: prediction error only upward; precision weighting
   via modulators; action as error minimization (active inference).
   -> cortex.hpp, retina/cochlea (change-only), modulation.hpp.
