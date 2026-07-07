#pragma once

#include "keyscope/core/IKeyStatsRepository.hpp"
#include "keyscope/database/DatabaseManager.hpp"

#include <mutex>

namespace keyscope::database {

class SQLiteKeyStatsRepository final : public core::IKeyStatsRepository {
public:
    explicit SQLiteKeyStatsRepository(DatabaseManager database);
    ~SQLiteKeyStatsRepository() override = default;

    void initialize() override;
    [[nodiscard]] std::int64_t upsertKeyboard(const core::KeyboardDevice& device) override;
    [[nodiscard]] core::Session startSession() override;
    void endSession(std::int64_t sessionId) override;
    void applyBatch(const std::vector<core::KeyUsageDelta>& batch) override;
    [[nodiscard]] core::KeyStatsSnapshot loadSnapshot() override;

private:
    DatabaseManager database_;
    std::mutex mutex_;
};

} // namespace keyscope::database
