#include "keyscope/analytics/AnalyticsEngine.hpp"
#include "keyscope/keyboard_mapper/GenericKeyboardLayoutMapper.hpp"

#include <cassert>
#include <chrono>
#include <memory>
#include <thread>

namespace {

class FakeRepository final : public keyscope::core::IKeyStatsRepository {
public:
    void initialize() override {}
    std::int64_t upsertKeyboard(const keyscope::core::KeyboardDevice&) override { return 1; }
    keyscope::core::Session startSession() override { return {}; }
    void endSession(std::int64_t) override {}

    void applyBatch(const std::vector<keyscope::core::KeyUsageDelta>& batch) override
    {
        applied += batch.size();
    }

    keyscope::core::KeyStatsSnapshot loadSnapshot() override { return {}; }

    std::size_t applied = 0;
};

} // namespace

int main()
{
    auto repository = std::make_shared<FakeRepository>();
    auto mapper = std::make_shared<keyscope::keyboard_mapper::GenericKeyboardLayoutMapper>();
    keyscope::analytics::AnalyticsEngine engine(repository, mapper, std::chrono::milliseconds(50));
    engine.setDefaultKeyboardId(1);
    engine.start();

    keyscope::core::KeyEvent event;
    event.virtualKey = 'A';
    event.scanCode = 30;
    event.state = keyscope::core::KeyState::Pressed;
    engine.enqueue(event);
    engine.enqueue(event);

    std::this_thread::sleep_for(std::chrono::milliseconds(80));
    const auto snapshot = engine.snapshot();
    engine.stop();

    assert(snapshot.totalPresses == 2);
    assert(!snapshot.keys.empty());
    assert(snapshot.keys.front().keyName == "A");
    assert(repository->applied >= 1);
    return 0;
}
