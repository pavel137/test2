#include "features/commands.h"
#include "core/globals.h"
#include "utils/utils.h"
#include <string>

namespace
{
	void ToggleFeature(bool &enabled, const char *msgFormat)
	{
		enabled = !enabled;
		Msg(msgFormat, enabled ? "ON" : "OFF");
	}
}

namespace Commands
{
	bool Handle(const char *cmdText)
	{
		std::string cmdBuffer(cmdText);
		char *cmd = cmdBuffer.data();
		TrimSpaces(cmd);

		if (strcmp(cmd, "bhop_toggle") == 0)
		{
			ToggleFeature(g_bBhopEnabled, "autobhop %s\n");
		}
		else if (strcmp(cmd, "opti_toggle") == 0)
		{
			ToggleFeature(g_bOptimizerEnabled, "strafe optimizer %s\n");
		}
		else if (strcmp(cmd, "autostrafe_toggle") == 0)
		{
			ToggleFeature(g_bAutostrafeEnabled, "autostrafe %s\n");
		}
		else if (strcmp(cmd, "trainer_toggle") == 0)
		{
			ToggleFeature(g_bTrainerEnabled, "strafe trainer %s\n");
		}
		else
		{
			char *valueText = strchr(cmd, ' ');
			if (valueText)
				*valueText++ = '\0';

			if (strcmp(cmd, "opti_gain") == 0)
			{
				if (valueText)
					g_flOptiGain = atof(valueText) / 100.0;
				Msg("optimizer target gain: %.2f%%\n", g_flOptiGain * 100.0);
			}
			else if (strcmp(cmd, "opti_power") == 0)
			{
				if (valueText)
					g_flOptiPower = atof(valueText) / 100.0;
				Msg("optimizer power: %.2f%%\n", g_flOptiPower * 100.0);
			}
			else if (strcmp(cmd, "opti_rng") == 0)
			{
				if (valueText)
					g_flOptiRng = atof(valueText);
				Msg("optimizer rng factor: %.2f\n", g_flOptiRng);
			}
			else
				return false;
		}

		return true;
	}
}
