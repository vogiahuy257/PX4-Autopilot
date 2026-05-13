#include "VerticalHandoverManager.hpp"

VerticalHandoverDecision VerticalHandoverManager::evaluate(const VerticalHandoverInput &input) const
{
	VerticalHandoverDecision decision{};

	if (!PX4_ISFINITE(input.candidateRawZ)) {
		decision.action = VerticalHandoverAction::KeepCurrent;
		return decision;
	}

	if (!input.currentOutputValid || !PX4_ISFINITE(input.currentOutputZ)) {
		decision.action = VerticalHandoverAction::DirectSwitch;
		decision.deltaZ = 0.0f;
		decision.offsetZ = 0.0f;
		return decision;
	}

	decision.deltaZ = input.candidateRawZ - input.currentOutputZ;

	if (fabsf(decision.deltaZ) <= _directGate) {
		decision.action = VerticalHandoverAction::DirectSwitch;
		decision.offsetZ = 0.0f;
		return decision;
	}

	decision.action = VerticalHandoverAction::OffsetSwitch;
	decision.offsetZ = input.currentOutputZ - input.candidateRawZ;

	return decision;
}
