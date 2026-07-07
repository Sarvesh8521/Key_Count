#pragma once

#include "keyscope/core/KeyStats.hpp"
#include "keyscope/core/KeyboardDevice.hpp"
#include "keyscope/core/Session.hpp"

#include <cstdint>
#include <vector>

namespace keyscope::core {

class IKeyStatsRepository {
public:
    virtual ~IKeyStatsRepository() = default;

    virtual void initialize() = 0;
    [[nodiscard]] virtual std::int64_t upsertKeyboard(const KeyboardDevice& device) = 0;
    [[nodiscard]] virtual Session startSession() = 0;
    virtual void endSession(std::int64_t sessionId) = 0;
    virtual void applyBatch(const std::vector<KeyUsageDelta>& batch) = 0;
    [[nodiscard]] virtual KeyStatsSnapshot loadSnapshot() = 0;
};

} // namespace keyscope::core
