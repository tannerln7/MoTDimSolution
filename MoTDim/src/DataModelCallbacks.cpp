/*
 *
 *    Copyright (c) 2020 Project CHIP Authors
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

/**
 * @file
 *   This file implements the handler for data model messages.
 */

#include "AppConfig.h"

#include <app-common/zap-generated/ids/Attributes.h>
#include <app-common/zap-generated/ids/Clusters.h>
#include <app/ConcreteAttributePath.h>
#include <lib/support/logging/CHIPLogging.h>
#include "sl_simple_rgb_pwm_led.h"
#include "sl_simple_rgb_pwm_led_instances.h"
#include "sl_led.h"

using namespace ::chip;
using namespace ::chip::app::Clusters;

void MatterPostAttributeChangeCallback(const chip::app::ConcreteAttributePath & attributePath, uint8_t type, uint16_t size,
                                       uint8_t * value)
{
    AttributeId attributeId = attributePath.mAttributeId;
    ClusterId clusterId                      = attributePath.mClusterId;
    EndpointId endpointId  = attributePath.mEndpointId;
    [[maybe_unused]] AttributeId attributeId = attributePath.mAttributeId;
    ChipLogProgress(Zcl, "Cluster callback: " ChipLogFormatMEI, ChipLogValueMEI(clusterId));

        // EP2: local dimmable light server - OnOff
    if (endpointId == 2 && clusterId == OnOff::Id &&
        attributeId == OnOff::Attributes::OnOff::Id)
    {
        bool on = (*value != 0);

        if (on) {
            sl_led_turn_on((sl_led_t *) &sl_simple_rgb_pwm_led_inst1);
        } else {
            sl_led_turn_off((sl_led_t *) &sl_simple_rgb_pwm_led_inst1);
        }
    }
    // EP2: local dimmable light server - LevelControl
    else if (endpointId == 2 && clusterId == LevelControl::Id &&
             attributeId == LevelControl::Attributes::CurrentLevel::Id)
    {
        // Matter level is 0–254 (0x00–0xFE). 0xFF is "invalid".
        uint8_t level8 = *value;

        // Guard against "invalid" level.
        if (level8 == 0xFF) {
            return;
        }

        // Map 0–254 → 0–65535 (simple linear map: 254 * 257 ≈ 65534)
        uint16_t pwm = static_cast<uint16_t>(level8) * 257u;

        // For RGB PWM driver, use level API (or set all channels to same value)
        sl_simple_rgb_pwm_led_set_color((sl_led_t *) &sl_simple_rgb_pwm_led_inst1, pwm, 0, 0);

        // Optional: enforce on/off at level edges
        if (level8 == 0) {
            sl_led_turn_off((sl_led_t *) &sl_simple_rgb_pwm_led_inst1);
        } else {
            sl_led_turn_on((sl_led_t *) &sl_simple_rgb_pwm_led_inst1);
        }
    }

    if (clusterId == Identify::Id)
    {
        ChipLogProgress(Zcl, "Identify attribute ID: " ChipLogFormatMEI " Type: %u Value: %u, length %u",
                        ChipLogValueMEI(attributeId), type, *value, size);
    }
}

/** @brief OnOff Cluster Init
 *
 * This function is called when a specific cluster is initialized. It gives the
 * application an opportunity to take care of cluster initialization procedures.
 * It is called exactly once for each endpoint where cluster is present.
 *
 * @param endpoint   Ver.: always
 *
 * TODO Issue #3841
 * emberAfOnOffClusterInitCallback happens before the stack initialize the cluster
 * attributes to the default value.
 * The logic here expects something similar to the deprecated Plugins callback
 * emberAfPluginOnOffClusterServerPostInitCallback.
 *
 */
void emberAfOnOffClusterInitCallback(EndpointId endpoint)
{
    // TODO: implement any additional Cluster Server init actions
}
