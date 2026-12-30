/*
   Copyright (c) 2016, The Linux Foundation. All rights reserved.
   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions are
   met:
    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above
      copyright notice, this list of conditions and the following
      disclaimer in the documentation and/or other materials provided
      with the distribution.
    * Neither the name of The Linux Foundation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

   THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
   WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
   MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
   ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
   BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
   CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
   SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
   BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
   WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
   OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
   IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <android-base/logging.h>
#include <cstdlib>
#include <fstream>
#include <string>
#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

#include "property_service.h"
#include "vendor_init.h"

#include "init_msm8916.h"

using android::init::property_set;
using namespace std;

const char *APP_INFO = "/proc/app_info";

void property_override(char const prop[], char const value[])
{
    prop_info *pi;

    pi = (prop_info*) __system_property_find(prop);
    if (pi)
        __system_property_update(pi, value, strlen(value));
    else
        __system_property_add(prop, strlen(prop), value, strlen(value));
}

void property_override_dual(char const system_prop[], char const vendor_prop[], char const value[])
{
    property_override(system_prop, value);
    property_override(vendor_prop, value);
}

void set_model(const char *model) {
    property_override("ro.build.product", model);
    property_override_dual("ro.product.device", "ro.vendor.product.device", model);
    property_override_dual("ro.product.model", "ro.vendor.product.model", model);
}

void init_target_properties()
{
    ifstream fin;
    string buf;

    fin.open(APP_INFO, ios::in);
    if (!fin) {
        LOG(ERROR) << __func__ << ": Failed to open " << APP_INFO;
        return;
    }

    while (getline(fin, buf))
        if (buf.find("huawei_fac_product_name") != string::npos)
            break;
    fin.close();

    /* Huawei Rio L03 */
    if (buf.find("RIO-L03") != string::npos) {
        set_model("RIO-L03");
        property_set("ro.telephony.default_network", "9");
        property_override("ro.build.description",
                          "RIO-L03-user 5.1.1 GRJ90 C567B140 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-L03/HNRIO-Q:5.1.1/HUAWEIRIO-L03/C567B140:user/release-keys");
    }
    /* Huawei Rio L02 */
    else if (buf.find("RIO-L02") != string::npos) {
        set_model("RIO-L02");
        property_set("ro.telephony.default_network", "9");
        property_override("ro.build.description",
                          "RIO-L02-user 5.1.1 GRJ90 C567B140 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-L02/HNRIO-Q:5.1.1/HUAWEIRIO-L02/C567B140:user/release-keys");
    }
    /* Huawei Rio L01 (LTE, GSM/WCDMA) */
    else if (buf.find("RIO-L01") != string::npos) {
        set_model("RIO-L01");
        property_set("ro.telephony.default_network", "9");
        property_override("ro.build.description",
                          "RIO-L01-user 5.1.1 GRJ90 C675B130 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-L01/HNRIO-Q:5.1.1/HUAWEIRIO-L01/C675B130:user/release-keys");
    }
    /* Huawei Rio AL00 (TD-SCDMA/LTE/GSM/WCDMA, CDMA, EvDo) */
    else if (buf.find("RIO-AL00") != string::npos) {
        set_model("RIO-AL00");
        property_set("ro.telephony.default_network", "22");
        property_override("ro.build.description",
                          "RIO-AL00-user 5.1.1 GRJ90 C92B175 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-AL00/HNRIO-Q:5.1.1/HUAWEIRIO-AL00/C92B175:user/release-keys");
    }
    /* RIO-UL00 (TD-SCDMA, GSM/WCDMA and LTE) */
    else if (buf.find("RIO-UL00") != string::npos) {
        set_model("RIO-UL00");
        property_set("ro.telephony.default_network", "20");
        property_override("ro.build.description",
                          "RIO-UL00-user 5.1.1 GRJ90 C00B140 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-UL00/HNRIO-Q:5.1.1/HUAWEIRIO-UL00/C00B140:user/release-keys");
    }
    /* RIO-CL00 (LTE, CDMA and EvDo) */
    else if (buf.find("RIO-CL00") != string::npos) {
        set_model("RIO-CL00");
        property_set("ro.telephony.default_network", "8");
        property_override("ro.build.description",
                          "RIO-CL00-user 5.1.1 GRJ90 C92B140 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-CL00/HNRIO-Q:5.1.1/HUAWEIRIO-CL00/C92B140:user/release-keys");
    }
    /* RIO-TL00H (TD-SCDMA, GSM and LTE) —— 必须在 RIO-TL00 之前 */
    else if (buf.find("RIO-TL00H") != string::npos) {
        set_model("RIO-TL00H");
        property_set("ro.telephony.default_network", "17");
        property_override("ro.build.description",
                          "RIO-TL00H-user 5.1.1 GRJ90 C00B140 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-TL00H/HNRIO-Q:5.1.1/HUAWEIRIO-TL00H/C00B140:user/release-keys");
    }
    /* RIO-TL00 (TD-SCDMA, GSM and LTE) */
    else if (buf.find("RIO-TL00") != string::npos) {
        set_model("RIO-TL00");
        property_set("ro.telephony.default_network", "17");
        property_override("ro.build.description",
                          "RIO-TL00-user 5.1.1 GRJ90 C00B140 release-keys");
        property_override_dual("ro.build.fingerprint", "ro.vendor.build.fingerprint",
                               "HUAWEI/RIO-TL00/HNRIO-Q:5.1.1/HUAWEIRIO-TL00/C00B140:user/release-keys");
    }
    else {
        LOG(ERROR) << __func__ << ": unexcepted huawei_fac_product_name!";
    }
}

