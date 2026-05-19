#ifndef VERTICAL_HANDOVER_MANAGER_HPP
#define VERTICAL_HANDOVER_MANAGER_HPP

#include <px4_platform_common/defines.h>
#include <cmath>
#include <cstdint>

enum class VerticalHandoverAction : uint8_t
{
	DirectSwitch = 0,
	OffsetSwitch = 1,
	KeepCurrent = 2
};

struct VerticalHandoverInput
{
	bool currentOutputValid{false};

	float currentOutputZ{NAN};
	float candidateRawZ{NAN};
};

struct VerticalHandoverDecision
{
	VerticalHandoverAction action{VerticalHandoverAction::KeepCurrent};

	float deltaZ{NAN};
	float offsetZ{0.0f};
};

class VerticalHandoverManager
{
public:
	/**
	 * Mô tả:
	 *   Cấu hình ngưỡng switch trực tiếp theo trục Z.
	 *
	 * Input:
	 *   directGate: nếu |candidate_z - current_z_out| nhỏ hơn ngưỡng này
	 *               thì switch trực tiếp, không cần offset.
	 *
	 * Logic:
	 *   - Chỉ dùng directGate để quyết định direct switch hay offset switch.
	 *   - Không dùng sai lệch Z để reject candidate.
	 *
	 * Output:
	 *   Không có output trực tiếp.
	 */
	void configure(float directGate)
	{
		_directGate = fmaxf(directGate, 0.0f);
	}

	/**
	 * Mô tả:
	 *   Đánh giá cách chuyển output Z khi selector đổi primary EKF instance.
	 *
	 * Input:
	 *   input.currentOutputZ: giá trị Z đang publish ra controller trước switch.
	 *   input.candidateRawZ: giá trị Z thô của candidate instance.
	 *
	 * Logic:
	 *   - Nếu chưa có output hiện tại hợp lệ thì switch trực tiếp.
	 *   - Nếu |Delta_z| nhỏ thì switch trực tiếp.
	 *   - Nếu |Delta_z| lớn thì switch kèm offset.
	 *   - Không reject switch theo Delta_z.
	 *
	 * Output:
	 *   Trả về DirectSwitch hoặc OffsetSwitch kèm offsetZ.
	 */
	VerticalHandoverDecision evaluate(const VerticalHandoverInput &input) const;

private:
	float _directGate{0.30f};
};

#endif // VERTICAL_HANDOVER_MANAGER_HPP
