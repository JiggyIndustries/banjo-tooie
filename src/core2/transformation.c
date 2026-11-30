#include "core2/transformation.h"

s32 D_8012B420;
typedef struct {
	u8 uiIcon;
	u8 currentHealth;
	u8 maxHealth;
}HealthInfo;

HealthInfo D_8011B640[21] = {{0, 0, 0}, {1, 0, 0}, {0x32, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0x31, 0, 0},
    {0x36, 0, 0}, {0x2D, 0, 0}, {0, 0, 0}, {0x10, 0, 0}, {0x5F, 0, 0}, {0x2F, 0,
    0}, {0x11, 0, 0}, {0x35, 0, 0}, {0x2E, 0, 0}, {0x34, 0, 0}, {0x37, 0, 0}, {0x30,
    0, 0}, {0x30, 0, 0}, {0, 0, 0}};

s32 func_800D4DD0(TransformationId arg0)
{
    if (D_8012B420 != 0)
    {
        switch (arg0)
        {
            default:
                break;
            case TRANSFORM_A_BANJO:
                arg0 = 1;
                break;
            case 4:
            case TRANSFORM_B_KAZOOIE:
                arg0 = 0;
                break;
        }
    }
    return arg0;

}

void transformation_affectCurrentHealth(TransformationId arg0, s32 arg1)
{
    if (arg0 == TRANSFORM_9_FIRST_PERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    if (arg1 < 0)
    {
        func_800FC660(0x74);
    }
    transformation_setCurrentHealth(arg0, transformation_getCurrentHealth(arg0) + arg1);
}

u8 transformation_getCurrentHealth(TransformationId arg0)
{
    if (arg0 == TRANSFORM_9_FIRST_PERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    return D_8011B640[func_800D4DD0(arg0)].currentHealth;
}


u8 transformation_getMaxHealth(TransformationId arg0)
{
    if (arg0 == TRANSFORM_9_FIRST_PERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    return D_8011B640[func_800D4DD0(arg0)].maxHealth;
}

s32 transformation_getStartMaxHealth(s32 arg0)
{
    switch (arg0)
    {
        case TRANSFORM_1_BK:
            return 5;
        case TRANSFORM_2_SNOWBALL:
            return 5;
        case TRANSFORM_6_BEE:
            return 3;
        case TRANSFORM_7_WASHING_MACHINE:
            return 6;
        case TRANSFORM_8_STONY:
            return 5;
        case TRANSFORM_A_BANJO:
            return 3;
        case TRANSFORM_B_KAZOOIE:
            return 2;
        case TRANSFORM_C_SUB:
            return 5;
        case TRANSFORM_D_MUMBO:
            return 4;
        case TRANSFORM_E_GOLDEN_GOLIATH:
            return 0;
        case TRANSFORM_F_DETONATOR:
            return 4;
        case TRANSFORM_10_VAN:
            return 0;
        case TRANSFORM_11_CLOCKWORK:
            return 0;
        case TRANSFORM_12_T_REX_SMALL:
            return 4;
        case TRANSFORM_13_T_REX_LARGE:
            return 0;
    }
    return 0;
}

s32 transformation_isNotSnowball(s32 arg0)
{
    if (arg0 == TRANSFORM_2_SNOWBALL)
    {
        return 0;
    }
    return 1;
}

void transformation_setCurrentHealth(TransformationId arg0, s32 arg1)
{
    s32 temp_v0;

    if (arg0 == TRANSFORM_9_FIRST_PERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    temp_v0 = func_800D4DD0(arg0);
    if (arg1 < 0)
    {
        arg1 = 0;
    }
    else
    {
        if (D_8011B640[temp_v0].maxHealth < arg1)
        {
            arg1 = D_8011B640[temp_v0].maxHealth;
        }
    }
    D_8011B640[temp_v0].currentHealth = arg1;
}

void func_800D5034(TransformationId arg0, TransformationId arg1)
{
    s32 health;
    s32 max;

    if (arg1 == TRANSFORM_9_FIRST_PERSON)
    {
        arg1 = TRANSFORM_1_BK;
    }
    health = D_8011B640[arg1].currentHealth;
    max = D_8011B640[arg1].maxHealth;
    switch (arg1)
    {
        case TRANSFORM_1_BK:
            switch (arg0)
            {
                case 0:
                case TRANSFORM_2_SNOWBALL:
                case TRANSFORM_6_BEE:
                case TRANSFORM_7_WASHING_MACHINE:
                case TRANSFORM_8_STONY:
                case TRANSFORM_C_SUB:
                case TRANSFORM_F_DETONATOR:
                case TRANSFORM_10_VAN:
                case TRANSFORM_12_T_REX_SMALL:
                case TRANSFORM_13_T_REX_LARGE:
                    health = max;
                    break;
                case TRANSFORM_A_BANJO:
                case TRANSFORM_B_KAZOOIE:
                    health = D_8011B640[TRANSFORM_A_BANJO].currentHealth + D_8011B640[TRANSFORM_B_KAZOOIE].currentHealth;
                    break;
            }
            break;
        case TRANSFORM_2_SNOWBALL:
            health = 1;
            break;
        case TRANSFORM_6_BEE:
        case TRANSFORM_7_WASHING_MACHINE:
        case TRANSFORM_8_STONY:
        case TRANSFORM_C_SUB:
        case TRANSFORM_D_MUMBO:
        case TRANSFORM_E_GOLDEN_GOLIATH:
        case TRANSFORM_F_DETONATOR:
        case TRANSFORM_10_VAN:
        case TRANSFORM_11_CLOCKWORK:
        case TRANSFORM_12_T_REX_SMALL:
        case TRANSFORM_13_T_REX_LARGE:
            health = max;
            break;
        case TRANSFORM_A_BANJO:
        case TRANSFORM_B_KAZOOIE:
            if ((arg0 == 0) != FALSE)
            {
                health = max;
                transformation_setCurrentHealth((arg1 == TRANSFORM_A_BANJO) ? TRANSFORM_B_KAZOOIE : TRANSFORM_A_BANJO, health);
            }
            else
            {
                health = D_8011B640[arg0].currentHealth / 2;
                if (arg1 == TRANSFORM_A_BANJO)
                {
                    health += D_8011B640[arg0].currentHealth % 2;
                }
                if (health == 0)
                {
                    health = 1;
                }
            }
            break;
    }
    transformation_setCurrentHealth(arg1, health);
}

void transformation_setAllMaxHealth(void)
{
	s32 numUpgrades;
	s32 transformIdx;
	s32 maxHealth;

	numUpgrades = _gcextra_entrypoint_0();
	D_8012B420 = 0;
	for (transformIdx = 0; transformIdx < 0x14; transformIdx++)
	{
		maxHealth = transformation_getStartMaxHealth(transformIdx);
		if (maxHealth != 0)
		{
			if (transformation_isNotSnowball(transformIdx))
			{
				maxHealth += numUpgrades;
			}
		}
		D_8011B640[transformIdx].maxHealth = maxHealth;
		D_8011B640[transformIdx].currentHealth = maxHealth;
	}
}

u8 transformation_getIcon(TransformationId arg0)
{
    if (arg0 == TRANSFORM_9_FIRST_PERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    return D_8011B640[arg0].uiIcon;
}

void func_800D5234(s32 arg0) {
    D_8012B420 = arg0;
}

s32 func_800D5240(void) {
    return D_8012B420;
}