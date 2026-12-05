// FDRS 量类型对照表。只有数据、没有逻辑，所以单独成文件（docs/07「文件名即职责」）。
#include "fdrs_types.h"

#include <stddef.h>

static const struct {
    int         type;
    const char *name;
    const char *unit;
} kQuantityTable[] = {
    { FDRS_T_TEMP,       "温度", "℃"   },
    { FDRS_T_HUMIDITY,   "湿度", "%"    },
    { FDRS_T_CO2,        "CO2",  "ppm"  },
    { FDRS_T_HEART_RATE, "心率", "bpm"  },
    { FDRS_T_SPO2,       "血氧", "%"    },
    { FDRS_T_NODE_ALIVE, "在线心跳", "%" },
};

void fdrs_describe_type(int type, const char **name, const char **unit)
{
    for (size_t i = 0; i < sizeof(kQuantityTable) / sizeof(kQuantityTable[0]); i++) {
        if (kQuantityTable[i].type == type) {
            if (name != NULL) {
                *name = kQuantityTable[i].name;
            }
            if (unit != NULL) {
                *unit = kQuantityTable[i].unit;
            }
            return;
        }
    }
    if (name != NULL) {
        *name = NULL;
    }
    if (unit != NULL) {
        *unit = NULL;
    }
}
