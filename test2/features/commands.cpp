#include "features/commands.h"

#include "features/config.h"

namespace
{
	void ToggleFeature(bool &enabled, const char *msg)
	{
		enabled = !enabled;
		Interfaces::cvar->ConsolePrintf(msg, enabled ? "ON" : "OFF");
	}

	void SetValue(float &setting, float value, bool hasValue, const char *msg, float scale = 1.0f)
	{
		if (hasValue)
		{
			setting = value / scale;
		}
		Interfaces::cvar->ConsolePrintf(msg, setting * scale);
	}
}

namespace Commands
{
	bool OnCbufAddText(const char *cmdText)
	{
		char cmd[64];
		float value = 0.0f;

		int n = std::sscanf(cmdText, "%63s %f", cmd, &value);
		if (n < 1)
		{
			return false;
		}

		std::string_view name(cmd);
		bool hasValue = n == 2 && std::isfinite(value);

		if (name == "bhop_toggle")
		{
			ToggleFeature(Config::bhopEnabled, "autobhop %s\n");
		}
		else if (name == "opti_toggle")
		{
			ToggleFeature(Config::optimizerEnabled, "strafe optimizer %s\n");
		}
		else if (name == "autostrafe_toggle")
		{
			ToggleFeature(Config::autoStrafeEnabled, "autostrafe %s\n");
		}
		else if (name == "trainer_toggle")
		{
			ToggleFeature(Config::trainerEnabled, "strafe trainer %s\n");
		}
		else if (name == "opti_gain")
		{
			SetValue(Config::optiGain, value, hasValue, "optimizer target gain: %.2f%%\n", 100.0f);
		}
		else if (name == "opti_power")
		{
			SetValue(Config::optiPower, value, hasValue, "optimizer power: %.2f%%\n", 100.0f);
		}
		else if (name == "opti_rng")
		{
			SetValue(Config::optiRng, value, hasValue, "optimizer rng factor: %.2f\n");
		}
		else
		{
			return false;
		}

		return true;
	}
}
