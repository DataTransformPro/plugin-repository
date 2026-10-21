#include <catch2/catch_session.hpp>
#include <catch2/catch_test_case_info.hpp>
#include <catch2/reporters/catch_reporter_event_listener.hpp>
#include <catch2/reporters/catch_reporter_registrars.hpp>

#include <QApplication>
#include <iostream>

namespace {
// prints "[tags] test name" as each test case starts, so a run shows which
// class ("[Axis]", "[BarPlot]", ...) and which test is executing - tags
// double as the "class name" here since these are plain TEST_CASEs, not
// TEST_CASE_METHOD fixtures (whose className Catch2 would otherwise basic-report)
class TestCaseNameListener : public Catch::EventListenerBase {
   public:
    using EventListenerBase::EventListenerBase;

    void testCaseStarting(Catch::TestCaseInfo const& testInfo) override {
        std::string tags;
        for (auto const& tag : testInfo.tags) {
            if (!tags.empty()) {
                tags += ", ";
            }
            tags += std::string(tag.original);
        }
        std::cout << "[" << tags << "] " << testInfo.name << std::endl;
    }
};
CATCH_REGISTER_LISTENER(TestCaseNameListener)
}  // namespace

// Several chart classes derive from QWidget and require a QApplication to
// exist before any of them are constructed. Default to the offscreen
// platform plugin so the suite runs headless (e.g. in CI); a real
// QT_QPA_PLATFORM set by the caller is left untouched.
int main(int argc, char* argv[]) {
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }

    QApplication app(argc, argv);
    return Catch::Session().run(argc, argv);
}
