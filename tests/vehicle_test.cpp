
#include <gtest/gtest.h>
#include "vehicle.h"

// ==========================================
// RISK ASSESSMENT TESTS
// ==========================================

// Test 1: Normal vehicle should have zero risk.
TEST(RiskAssessment, NormalVehicle) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 30;
    v.vibration = 0;
    v.smoke = 0;

    EXPECT_EQ(calculateRiskScore(&v), 0);
}

// Test 2: High temperature.
TEST(RiskAssessment, HighTemperature) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 85;

    EXPECT_EQ(calculateRiskScore(&v), 20);
}

// Test 3: High vibration.
TEST(RiskAssessment, HighVibration) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 30;
    v.vibration = 7;

    EXPECT_EQ(calculateRiskScore(&v), 15);
}

// Test 4: Low battery.
TEST(RiskAssessment, LowBattery) {
    Vehicle v{};
    v.battery = 30;
    v.temperature = 30;

    EXPECT_EQ(calculateRiskScore(&v), 12);
}

// Test 5: Smoke detection.
TEST(RiskAssessment, SmokeDetected) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 30;
    v.smoke = 1;

    EXPECT_EQ(calculateRiskScore(&v), 25);
}

// Test 6: Combined risk should be capped at 100.
TEST(RiskAssessment, RiskScoreMaximum100) {
    Vehicle v{};
    v.battery = 10;
    v.temperature = 95;
    v.vibration = 9;
    v.smoke = 1;

    EXPECT_EQ(calculateRiskScore(&v), 100);
}

// Test 7: Null vehicle pointer.
TEST(RiskAssessment, NullVehicle) {
    EXPECT_EQ(calculateRiskScore(nullptr), 0);
}

// Test 8: Temperature exactly 70.
TEST(RiskAssessment, TemperatureBoundary70) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 70;

    EXPECT_EQ(calculateRiskScore(&v), 0);
}

// Test 9: Temperature exactly 80.
TEST(RiskAssessment, TemperatureBoundary80) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 80;

    EXPECT_EQ(calculateRiskScore(&v), 10);
}

// Test 10: Temperature exactly 90.
TEST(RiskAssessment, TemperatureBoundary90) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 90;

    EXPECT_EQ(calculateRiskScore(&v), 20);
}

// Test 11: Vibration exactly 4.
TEST(RiskAssessment, VibrationBoundary4) {
    Vehicle v{};
    v.battery = 100;
    v.vibration = 4;

    EXPECT_EQ(calculateRiskScore(&v), 8);
}

// Test 12: Vibration exactly 6.
TEST(RiskAssessment, VibrationBoundary6) {
    Vehicle v{};
    v.battery = 100;
    v.vibration = 6;

    EXPECT_EQ(calculateRiskScore(&v), 15);
}

// Test 13: Vibration exactly 8.
TEST(RiskAssessment, VibrationBoundary8) {
    Vehicle v{};
    v.battery = 100;
    v.vibration = 8;

    EXPECT_EQ(calculateRiskScore(&v), 25);
}

// Test 14: Battery exactly 20.
TEST(RiskAssessment, BatteryBoundary20) {
    Vehicle v{};
    v.battery = 20;

    EXPECT_EQ(calculateRiskScore(&v), 12);
}

// Test 15: Battery exactly 40.
TEST(RiskAssessment, BatteryBoundary40) {
    Vehicle v{};
    v.battery = 40;

    EXPECT_EQ(calculateRiskScore(&v), 5);
}

// Test 16: Battery exactly 60.
TEST(RiskAssessment, BatteryBoundary60) {
    Vehicle v{};
    v.battery = 60;

    EXPECT_EQ(calculateRiskScore(&v), 0);
}


// ==========================================
// MISSION STATUS TESTS
// ==========================================

// Test 17: Vehicle mission ready.
TEST(MissionStatus, ReadyVehicle) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 30;

    EXPECT_STREQ(getMissionStatus(&v, 0), "READY");
}

// Test 18: Vehicle mission warning.
TEST(MissionStatus, WarningVehicle) {
    Vehicle v{};
    v.battery = 50;
    v.temperature = 30;

    EXPECT_STREQ(getMissionStatus(&v, 30), "WARNING");
}

// Test 19: High risk means not ready.
TEST(MissionStatus, HighRiskNotReady) {
    Vehicle v{};
    v.battery = 80;
    v.temperature = 30;

    EXPECT_STREQ(getMissionStatus(&v, 60), "NOT READY");
}

// Test 20: Smoke detected means not ready.
TEST(MissionStatus, SmokeNotReady) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 30;
    v.smoke = 1;

    EXPECT_STREQ(getMissionStatus(&v, 25), "NOT READY");
}

// Test 21: Null vehicle means not ready.
TEST(MissionStatus, NullVehicle) {
    EXPECT_STREQ(getMissionStatus(nullptr, 0), "NOT READY");
}

// Test 22: Risk score 29 should be ready.
TEST(MissionStatus, RiskScore29Ready) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 30;

    EXPECT_STREQ(getMissionStatus(&v, 29), "READY");
}

// Test 23: Battery below 20 means not ready.
TEST(MissionStatus, CriticalLowBattery) {
    Vehicle v{};
    v.battery = 19;
    v.temperature = 30;

    EXPECT_STREQ(getMissionStatus(&v, 20), "NOT READY");
}

// Test 24: Temperature above 90 means not ready.
TEST(MissionStatus, CriticalTemperature) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 91;

    EXPECT_STREQ(getMissionStatus(&v, 30), "NOT READY");
}

// Test 25: Temperature above 80 gives warning.
TEST(MissionStatus, HighTemperatureWarning) {
    Vehicle v{};
    v.battery = 100;
    v.temperature = 81;

    EXPECT_STREQ(getMissionStatus(&v, 10), "WARNING");
}

// Test 26: Battery below 40 gives warning.
TEST(MissionStatus, LowBatteryWarning) {
    Vehicle v{};
    v.battery = 39;
    v.temperature = 30;

    EXPECT_STREQ(getMissionStatus(&v, 5), "WARNING");
}

#include <filesystem>
#include <chrono>
#include "storage.h"

// ==========================================
// STORAGE INTEGRATION TESTS
// ==========================================

class StorageTest : public ::testing::Test {
protected:
    std::filesystem::path originalPath;
    std::filesystem::path testPath;

    void SetUp() override {
        originalPath = std::filesystem::current_path();

        auto stamp =
            std::chrono::steady_clock::now()
                .time_since_epoch().count();

        testPath =
            std::filesystem::temp_directory_path() /
            ("VehicleProtectionTest_" + std::to_string(stamp));

        std::filesystem::create_directories(testPath / "data");
        std::filesystem::create_directories(testPath / "logs");
        std::filesystem::create_directories(testPath / "reports");

        std::filesystem::current_path(testPath);
    }

    void TearDown() override {
        std::filesystem::current_path(originalPath);

        std::error_code error;
        std::filesystem::remove_all(testPath, error);
    }
};

// Test 27: Save vehicle and load it back.
TEST_F(StorageTest, SaveAndLoadVehicle) {
    Vehicle original{};
    original.id = 101;
    strcpy(original.name, "Test Vehicle");
    strcpy(original.model, "Defence Model");
    original.year = 2024;
    original.battery = 85;
    original.temperature = 40;
    original.vibration = 2;
    original.smoke = 0;
    original.operatingHours = 100;
    original.riskScore = 0;

    saveVehicles(&original, 1);

    Vehicle loaded[MAX_VEHICLES]{};
    int count = 0;

    loadVehicles(loaded, &count);

    ASSERT_EQ(count, 1);
    EXPECT_EQ(loaded[0].id, original.id);
    EXPECT_STREQ(loaded[0].name, original.name);
    EXPECT_STREQ(loaded[0].model, original.model);
    EXPECT_EQ(loaded[0].year, original.year);
    EXPECT_FLOAT_EQ(loaded[0].battery, original.battery);
    EXPECT_FLOAT_EQ(loaded[0].temperature, original.temperature);
}

// Test 28: Save health history and retrieve it.
TEST_F(StorageTest, SaveAndLoadHealthHistory) {
    Vehicle v{};
    v.id = 102;
    strcpy(v.name, "History Test");
    strcpy(v.model, "Test Model");
    v.year = 2024;
    v.battery = 75;
    v.temperature = 45;
    v.vibration = 3;
    v.smoke = 0;
    v.operatingHours = 120;

    saveHealthHistory(&v);

    HealthReading readings[3]{};

    int count = loadRecentHealthHistory(
        v.id, readings, 3
    );

    ASSERT_EQ(count, 1);
    EXPECT_FLOAT_EQ(readings[0].battery, v.battery);
    EXPECT_FLOAT_EQ(readings[0].temperature, v.temperature);
    EXPECT_FLOAT_EQ(readings[0].vibration, v.vibration);
    EXPECT_EQ(readings[0].smoke, v.smoke);
}
