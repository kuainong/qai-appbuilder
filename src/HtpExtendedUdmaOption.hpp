//==============================================================================
//
// Copyright (c) 2026, Qualcomm Innovation Center, Inc. All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause
//
//==============================================================================
//
// HtpExtendedUdmaOption.hpp
//
// Self-contained helper that encapsulates the HTP "extended UDMA"
// (far-mapping) custom context config as an independent, reusable unit.
//
// This is a newly added file: it does not modify or replace any pre-existing
// QnnInferenceEngine logic (e.g. the enabled-graphs context config). It only
// provides a small object that knows how to turn its own enabled/disabled
// state into a QnnContext_Config_t* entry, so that QnnInferenceEngine can
// treat "extended UDMA" as one independent, appendable context option
// instead of a set of scattered member variables + inline logic.
//
// Usage (inside QnnInferenceEngine):
//   HtpExtendedUdmaOption m_udmaOption;
//   ...
//   void setUseExtendedUdma(bool enable) { m_udmaOption.setEnabled(enable); }
//   ...
//   // inside setupContextConfigs():
//   m_udmaOption.appendTo(m_contextConfigPtrs);
//
//==============================================================================
#pragma once

#include <vector>

#include "HTP/QnnHtpContext.h"
#include "QnnContext.h"

namespace qnn {
namespace tools {
namespace qnn_app {

/// Encapsulates the QNN_HTP_CONTEXT_CONFIG_OPTION_USE_EXTENDED_UDMA
/// custom context configuration.
///
/// Availability and compatibility with other context options are
/// backend-, platform-, and QAIRT-version-dependent.
class HtpExtendedUdmaOption {
 public:
  /// Enable/disable extended UDMA. Mirrors the original setter semantics
  /// 1:1 - no behavior change versus the inline implementation it replaces.
  void setEnabled(bool enable) { m_enabled = enable; }

  bool isEnabled() const { return m_enabled; }

  /// If enabled, populates the internal QnnHtpContext_CustomConfig_t /
  /// QnnContext_Config_t storage and appends a pointer to outConfigs.
  /// Returns true if an entry was appended, false if this option is
  /// currently disabled (outConfigs is left untouched in that case).
  ///
  /// The pointer appended to outConfigs aliases this object's internal
  /// storage (m_customCfg / m_contextCfg), matching the lifetime pattern
  /// used elsewhere in QnnInferenceEngine (e.g. m_enabledGraphsCfg): the
  /// storage lives as long as this object does, which in turn lives as
  /// long as the owning QnnInferenceEngine instance.
  bool appendTo(std::vector<QnnContext_Config_t*>& outConfigs) {
    if (!m_enabled) {
      return false;
    }
    m_customCfg.option = QnnHtpContext_ConfigOption_t::QNN_HTP_CONTEXT_CONFIG_OPTION_USE_EXTENDED_UDMA;
    m_customCfg.useExtendedUdma = true;
    m_contextCfg.option         = QNN_CONTEXT_CONFIG_OPTION_CUSTOM;
    m_contextCfg.customConfig   = static_cast<QnnContext_CustomConfig_t>(&m_customCfg);
    outConfigs.push_back(&m_contextCfg);
    return true;
  }

 private:
  bool m_enabled = false;
  QnnHtpContext_CustomConfig_t m_customCfg{};
  QnnContext_Config_t m_contextCfg{};
};

}  // namespace qnn_app
}  // namespace tools
}  // namespace qnn