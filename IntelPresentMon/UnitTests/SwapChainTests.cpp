// Copyright (C) 2025 Intel Corporation
// SPDX-License-Identifier: MIT
#include "CppUnitTest.h"
#include <CommonUtilities/test/FloatAssert.h>
#include "../CommonUtilities/mc/SwapChainState.h"
#include "../CommonUtilities/mc/MetricsTypes.h"
#include "../CommonUtilities/mc/UnifiedSwapChain.h"
#include "../CommonUtilities/qpc.h"
#include <memory>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using pmon::util::test::AssertAreEqualWithinTolerance;

namespace MetricsCoreTests
{
    TEST_CLASS(SwapChainStateTests)
    {
    public:
        
        TEST_METHOD(DefaultConstruction_AllFieldsInitialized)
        {
            // Test with a simple type to verify default initialization
            pmon::util::metrics::SwapChainCoreState swapChain;
            
            // Verify timing state defaults to 0
            Assert::AreEqual(uint64_t(0), swapChain.lastSimStartTime);
            Assert::AreEqual(uint64_t(0), swapChain.lastDisplayedSimStartTime);
            Assert::AreEqual(uint64_t(0), swapChain.lastDisplayedScreenTime);
            Assert::AreEqual(uint64_t(0), swapChain.lastDisplayedAppScreenTime);
            Assert::AreEqual(uint64_t(0), swapChain.firstAppSimStartTime);
            
            // Verify dropped frame tracking defaults to 0
            Assert::AreEqual(uint64_t(0), swapChain.lastReceivedNotDisplayedAllInputTime);
            Assert::AreEqual(uint64_t(0), swapChain.lastReceivedNotDisplayedMouseClickTime);
            Assert::AreEqual(uint64_t(0), swapChain.lastReceivedNotDisplayedAppProviderInputTime);
            Assert::AreEqual(uint64_t(0), swapChain.lastReceivedNotDisplayedPclSimStart);
            Assert::AreEqual(uint64_t(0), swapChain.lastReceivedNotDisplayedPclInputTime);
            
            // Verify PC Latency accumulation defaults to 0.0
            Assert::AreEqual(0.0, swapChain.accumulatedInput2FrameStartTime);
            
            // Verify NVIDIA-specific defaults to 0
            Assert::AreEqual(uint64_t(0), swapChain.lastDisplayedFlipDelay);
            
            // Verify animation error source defaults to CpuStart
            Assert::IsTrue(swapChain.animationErrorSource == pmon::util::metrics::AnimationErrorSource::CpuStart);
            
            // Verify optional presents are empty
            Assert::IsFalse(swapChain.lastPresent.has_value());
            Assert::IsFalse(swapChain.lastAppPresent.has_value());
        }

        TEST_METHOD(OptionalPresents_HasValue)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};
            
            // Initially empty
            Assert::IsFalse(swapChain.lastPresent.has_value());
            Assert::IsFalse(swapChain.lastAppPresent.has_value());

            pmon::util::metrics::FrameData present[2]{};
            present[0].appFrameId = 1;
            present[1].appFrameId = 2;

            // Set lastPresent
            swapChain.lastPresent = present[0];
            Assert::IsTrue(swapChain.lastPresent.has_value());
            Assert::AreEqual((uint32_t)1, swapChain.lastPresent.value().appFrameId);
            Assert::IsFalse(swapChain.lastAppPresent.has_value());
            
            // Set lastAppPresent
            swapChain.lastAppPresent = present[1];
            Assert::IsTrue(swapChain.lastPresent.has_value());
            Assert::IsTrue(swapChain.lastAppPresent.has_value());
            Assert::AreEqual((uint32_t)1, swapChain.lastPresent.value().appFrameId);
            Assert::AreEqual((uint32_t)2, swapChain.lastAppPresent.value().appFrameId);
            
            // Reset lastPresent
            swapChain.lastPresent.reset();
            Assert::IsFalse(swapChain.lastPresent.has_value());
            Assert::IsTrue(swapChain.lastAppPresent.has_value());
        }

        TEST_METHOD(TimingState_AssignmentAndRetrieval)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};

            // Set timing values
            swapChain.lastSimStartTime = 1000;
            swapChain.lastDisplayedSimStartTime = 2000;
            swapChain.lastDisplayedScreenTime = 3000;
            swapChain.lastDisplayedAppScreenTime = 4000;
            swapChain.firstAppSimStartTime = 5000;
            
            // Verify retrieval
            Assert::AreEqual(uint64_t(1000), swapChain.lastSimStartTime);
            Assert::AreEqual(uint64_t(2000), swapChain.lastDisplayedSimStartTime);
            Assert::AreEqual(uint64_t(3000), swapChain.lastDisplayedScreenTime);
            Assert::AreEqual(uint64_t(4000), swapChain.lastDisplayedAppScreenTime);
            Assert::AreEqual(uint64_t(5000), swapChain.firstAppSimStartTime);
        }

        TEST_METHOD(DroppedFrameTracking_AssignmentAndRetrieval)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};
            
            // Set dropped frame tracking values
            swapChain.lastReceivedNotDisplayedAllInputTime = 1111;
            swapChain.lastReceivedNotDisplayedMouseClickTime = 2222;
            swapChain.lastReceivedNotDisplayedAppProviderInputTime = 3333;
            swapChain.lastReceivedNotDisplayedPclSimStart = 4444;
            swapChain.lastReceivedNotDisplayedPclInputTime = 5555;
            
            // Verify retrieval
            Assert::AreEqual(uint64_t(1111), swapChain.lastReceivedNotDisplayedAllInputTime);
            Assert::AreEqual(uint64_t(2222), swapChain.lastReceivedNotDisplayedMouseClickTime);
            Assert::AreEqual(uint64_t(3333), swapChain.lastReceivedNotDisplayedAppProviderInputTime);
            Assert::AreEqual(uint64_t(4444), swapChain.lastReceivedNotDisplayedPclSimStart);
            Assert::AreEqual(uint64_t(5555), swapChain.lastReceivedNotDisplayedPclInputTime);
        }

        TEST_METHOD(PCLatencyAccumulation_DoubleType)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};
            
            // Initially 0.0
            Assert::AreEqual(0.0, swapChain.accumulatedInput2FrameStartTime);
            
            // Set value
            swapChain.accumulatedInput2FrameStartTime = 16.7;
            AssertAreEqualWithinTolerance(16.7, swapChain.accumulatedInput2FrameStartTime, 0.001);
            
            // Accumulate more
            swapChain.accumulatedInput2FrameStartTime += 8.3;
            AssertAreEqualWithinTolerance(25.0, swapChain.accumulatedInput2FrameStartTime, 0.001);
            
            // Reset
            swapChain.accumulatedInput2FrameStartTime = 0.0;
            Assert::AreEqual(0.0, swapChain.accumulatedInput2FrameStartTime);
        }

        TEST_METHOD(AnimationErrorSource_EnumAssignment)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};
            
            // Default is CpuStart
            Assert::IsTrue(swapChain.animationErrorSource == pmon::util::metrics::AnimationErrorSource::CpuStart);
            
            // Change to AppProvider
            swapChain.animationErrorSource = pmon::util::metrics::AnimationErrorSource::AppProvider;
            Assert::IsTrue(swapChain.animationErrorSource == pmon::util::metrics::AnimationErrorSource::AppProvider);
            Assert::IsFalse(swapChain.animationErrorSource == pmon::util::metrics::AnimationErrorSource::CpuStart);
            
            // Change to PCLatency
            swapChain.animationErrorSource = pmon::util::metrics::AnimationErrorSource::PCLatency;
            Assert::IsTrue(swapChain.animationErrorSource == pmon::util::metrics::AnimationErrorSource::PCLatency);
            Assert::IsFalse(swapChain.animationErrorSource == pmon::util::metrics::AnimationErrorSource::AppProvider);
        }

        TEST_METHOD(NvidiaFlipDelay_AssignmentAndRetrieval)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};
            
            // Default is 0
            Assert::AreEqual(uint64_t(0), swapChain.lastDisplayedFlipDelay);
            
            // Set value
            swapChain.lastDisplayedFlipDelay = 8888;
            Assert::AreEqual(uint64_t(8888), swapChain.lastDisplayedFlipDelay);
        }

        TEST_METHOD(MultipleFrameDataFields)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};
            pmon::util::metrics::FrameData present;

            present.appFrameId = 7777;
            present.presentStartTime = 5555;
            present.timeInPresent = 2000;

            // Store in core state
            swapChain.lastPresent = present;
            
            // Verify access
            Assert::IsTrue(swapChain.lastPresent.has_value());
            Assert::AreEqual(uint32_t(7777), swapChain.lastPresent.value().appFrameId);
            Assert::AreEqual(uint64_t(5555), swapChain.lastPresent.value().presentStartTime);
            Assert::AreEqual(uint64_t(2000), swapChain.lastPresent.value().timeInPresent);
        }

        TEST_METHOD(StateTransitions_SimulateFrameProcessing)
        {
            pmon::util::metrics::SwapChainCoreState swapChain{};
            
            // Frame 1: First frame received
            pmon::util::metrics::FrameData presentOne;

            presentOne.presentStartTime = 1000;
            presentOne.appFrameId = 1;
            swapChain.lastPresent = presentOne;
            swapChain.lastSimStartTime = 1000;
            Assert::AreEqual(true, swapChain.lastPresent.has_value());

            // Frame 2: Next frame received
            pmon::util::metrics::FrameData presentTwo;

            int frame2 = 2000;
            swapChain.lastPresent = presentTwo;
            swapChain.lastSimStartTime = 2000;

            // Frame 2 displayed: Update display state
            swapChain.lastDisplayedSimStartTime = 2000;
            swapChain.lastDisplayedScreenTime = 2016;  // +16ms latency
            swapChain.lastDisplayedAppScreenTime = 2016;
            Assert::AreEqual(uint64_t(2016), swapChain.lastDisplayedScreenTime);

            // Frame 3
            pmon::util::metrics::FrameData presentThree;
            swapChain.lastPresent = presentThree;
            swapChain.lastReceivedNotDisplayedAllInputTime = 2990;
            Assert::AreEqual(uint64_t(2990), swapChain.lastReceivedNotDisplayedAllInputTime);
        }

        TEST_METHOD(CopySemantics_Independent)
        {
            // Verify that copies are independent (important for value types)
            pmon::util::metrics::SwapChainCoreState swapChainOne{};
            pmon::util::metrics::FrameData presents[3];
            
            // Set state in core1
            swapChainOne.lastSimStartTime = 1234;
            swapChainOne.lastPresent = presents[1];
            swapChainOne.accumulatedInput2FrameStartTime = 16.7;
            
            pmon::util::metrics::SwapChainCoreState swapChainTwo{};
            
            // SwapChainOne to SwapChainTwo
            swapChainTwo = swapChainOne;

            // Verify core2 has same values
            Assert::AreEqual(uint64_t(1234), swapChainTwo.lastSimStartTime);
            //Assert::AreEqual(presents[1], *swapChainTwo.lastPresent);
            AssertAreEqualWithinTolerance(16.7, swapChainTwo.accumulatedInput2FrameStartTime, 0.001);
            
            // Modify SwapChainTwo
            swapChainTwo.lastSimStartTime = 5678;
            swapChainTwo.lastPresent = presents[2];
            
            // Verify core1 is unchanged
            Assert::AreEqual(uint64_t(1234), swapChainOne.lastSimStartTime);
            //Assert::AreEqual(presents[1], *swapChainOne.lastPresent);
        }

        TEST_METHOD(UpdateAfterReadyDisplayRow_NotDisplayed_PreservesLastDisplayedState)
        {
            // Regression: the not-displayed branch was resetting lastDisplayedScreenTime
            // and lastDisplayedFlipDelay to 0. A dropped present does not change what is
            // currently on screen, so those fields must be preserved.
            pmon::util::metrics::SwapChainCoreState chain{};
            chain.lastDisplayedScreenTime = 12345;
            chain.lastDisplayedFlipDelay  = 99;

            pmon::util::metrics::ReadyDisplayRow row{};
            row.isDisplayed = false;
            row.isAppFrame  = true;

            chain.UpdateAfterReadyDisplayRow(row);

            Assert::AreEqual(uint64_t(12345), chain.lastDisplayedScreenTime,
                L"lastDisplayedScreenTime must not be cleared by a not-displayed row.");
            Assert::AreEqual(uint64_t(99), chain.lastDisplayedFlipDelay,
                L"lastDisplayedFlipDelay must not be cleared by a not-displayed row.");
        }
    };

    // The console statistics line prints these averages. See UnifiedSwapChain::UpdateAverages().
    TEST_CLASS(ConsoleAverageTests)
    {
        using FrameMetrics = pmon::util::metrics::FrameMetrics;
        using UnifiedSwapChain = pmon::util::metrics::UnifiedSwapChain;

        static constexpr double kTolerance = 0.0001;

        static FrameMetrics MakeAppRow(double cpuBusy, double cpuWait, double gpuTime)
        {
            FrameMetrics m{};
            m.frameType = FrameType::Application;
            m.msCPUBusy = cpuBusy;
            m.msCPUWait = cpuWait;
            m.msGPUTime = gpuTime;
            return m;
        }

        // Same shape as CalculateCpuGpuMetrics() gives a generated frame: CPU is missing, GPU is 0.
        static FrameMetrics MakeGeneratedRow()
        {
            FrameMetrics m{};
            m.frameType = FrameType::Intel_XEFG;
            m.msCPUBusy = pmon::util::metrics::MissingFrameMetricValue();
            m.msCPUWait = pmon::util::metrics::MissingFrameMetricValue();
            m.msGPUTime = 0.0;
            return m;
        }

        // 10 ms CPU (9 busy, 1 wait) and 7 ms GPU, in ticks of 0.1 us.
        static pmon::util::metrics::FrameData MakePresent(uint64_t index)
        {
            pmon::util::metrics::FrameData p{};
            p.presentStartTime = 1'000'000 + index * 100'000;
            p.timeInPresent = 10'000;
            p.gpuStartTime = p.presentStartTime - 50'000;
            p.gpuDuration = 60'000;
            p.readyTime = p.gpuStartTime + 70'000;
            p.finalState = PresentResult::Presented;
            return p;
        }

    public:
        TEST_METHOD(ApplicationRowUpdatesGpuAverage)
        {
            UnifiedSwapChain chain{};
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));

            AssertAreEqualWithinTolerance(10.0, chain.avgCPUDuration, kTolerance);
            AssertAreEqualWithinTolerance(9.5, chain.avgGPUDuration, kTolerance);
        }

        TEST_METHOD(GeneratedRowLeavesCpuAverageAlone)
        {
            UnifiedSwapChain chain{};
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));
            chain.UpdateAverages(MakeGeneratedRow());
            AssertAreEqualWithinTolerance(10.0, chain.avgCPUDuration, kTolerance);

            // The average must also keep working afterwards.
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));
            AssertAreEqualWithinTolerance(10.0, chain.avgCPUDuration, kTolerance);
        }

        TEST_METHOD(GeneratedRowLeavesGpuAverageAlone)
        {
            UnifiedSwapChain chain{};
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));
            chain.UpdateAverages(MakeGeneratedRow());
            AssertAreEqualWithinTolerance(9.5, chain.avgGPUDuration, kTolerance);
        }

        TEST_METHOD(GeneratedRowStillUpdatesDisplayAverages)
        {
            UnifiedSwapChain chain{};
            auto generated = MakeGeneratedRow();
            generated.msUntilDisplayed = 5.0;
            generated.msDisplayLatency = 12.0;
            generated.msDisplayedTime = 8.0;
            generated.msBetweenDisplayChange = 7.0;
            chain.UpdateAverages(generated);

            AssertAreEqualWithinTolerance(12.0, chain.avgDisplayLatency, kTolerance);
            AssertAreEqualWithinTolerance(8.0, chain.avgDisplayedTime, kTolerance);
            AssertAreEqualWithinTolerance(5.0, chain.avgMsUntilDisplayed, kTolerance);
            AssertAreEqualWithinTolerance(7.0, chain.avgMsBetweenDisplayChange, kTolerance);
        }

        TEST_METHOD(NotDisplayedRowLeavesDisplayAveragesAlone)
        {
            UnifiedSwapChain chain{};
            auto displayed = MakeAppRow(6.0, 4.0, 9.5);
            displayed.msUntilDisplayed = 5.0;
            displayed.msDisplayLatency = 12.0;
            displayed.msDisplayedTime = 8.0;
            chain.UpdateAverages(displayed);
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));

            AssertAreEqualWithinTolerance(12.0, chain.avgDisplayLatency, kTolerance);
            AssertAreEqualWithinTolerance(8.0, chain.avgDisplayedTime, kTolerance);
            AssertAreEqualWithinTolerance(5.0, chain.avgMsUntilDisplayed, kTolerance);
        }

        TEST_METHOD(CpuAverageSmoothsOverRows)
        {
            UnifiedSwapChain chain{};
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));
            chain.UpdateAverages(MakeAppRow(16.0, 4.0, 19.5));
            AssertAreEqualWithinTolerance(10.0 + 0.0165 * 10.0, chain.avgCPUDuration, kTolerance);
        }

        TEST_METHOD(GpuAverageSmoothsOverRows)
        {
            UnifiedSwapChain chain{};
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 19.5));
            AssertAreEqualWithinTolerance(9.5 + 0.0165 * 10.0, chain.avgGPUDuration, kTolerance);
        }

        // An application frame with no GPU work resets the GPU average to 0, and the next frame
        // restarts it, as in version 2.4.1.
        TEST_METHOD(ApplicationRowWithoutGpuTimeResetsGpuAverage)
        {
            UnifiedSwapChain chain{};
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 9.5));
            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 0.0));
            Assert::AreEqual(0.f, chain.avgGPUDuration);
            AssertAreEqualWithinTolerance(10.0, chain.avgCPUDuration, kTolerance);

            chain.UpdateAverages(MakeAppRow(6.0, 4.0, 19.5));
            AssertAreEqualWithinTolerance(19.5, chain.avgGPUDuration, kTolerance);
        }

        // A missing CPU value is what tells UpdateAverages() that a row is not an application frame.
        // Check that against rows from the real pipeline: application rows, displayed or not and
        // with or without frame types or GPU work, always have a CPU value, and other rows never do.
        TEST_METHOD(OnlyNonApplicationRowsHaveMissingCpuTime)
        {
            const pmon::util::QpcConverter qpc(10'000'000, 0);
            const FrameType types[] = {
                FrameType::NotSet, FrameType::Unspecified, FrameType::Application, FrameType::Repeated,
                FrameType::Intel_XEFG, FrameType::AMD_AFMF, FrameType::AMD_FSR_FG,
            };
            for (const auto type : types) {
                for (const bool displayed : { true, false }) {
                    for (const bool hasTiming : { true, false }) {
                        UnifiedSwapChain chain{};
                        size_t typeCount = 0;
                        for (uint64_t i = 0; i < 6; ++i) {
                            auto p = MakePresent(i);
                            if (!hasTiming) {
                                p.timeInPresent = 0;
                                p.gpuStartTime = 0;
                                p.gpuDuration = 0;
                                p.readyTime = 0;
                            }
                            if (!displayed) {
                                p.finalState = PresentResult::Discarded;
                            }
                            // Alternate with application frames so that held rows are released.
                            const auto rowType = (i & 1) ? type : FrameType::Application;
                            p.displayed.PushBack({ rowType, p.presentStartTime + 80'000 });
                            for (const auto& row : chain.ProcessPresent(qpc, std::move(p))) {
                                const auto& m = row.computed.metrics;
                                const bool isApp = m.frameType == FrameType::Application ||
                                    m.frameType == FrameType::NotSet;
                                Assert::AreEqual(!isApp,
                                    pmon::util::metrics::IsMissingFrameMetricValue(m.msCPUBusy + m.msCPUWait));
                                if (m.frameType == type) {
                                    ++typeCount;
                                }
                            }
                        }
                        Assert::IsTrue(typeCount > 0);
                    }
                }
            }
        }

        TEST_METHOD(PipelineWithoutFrameTypesGivesCpuAndGpuAverages)
        {
            const pmon::util::QpcConverter qpc(10'000'000, 0);
            UnifiedSwapChain chain{};
            for (uint64_t i = 0; i < 8; ++i) {
                auto p = MakePresent(i);
                p.displayed.PushBack({ FrameType::NotSet, p.presentStartTime + 80'000 });
                for (const auto& row : chain.ProcessPresent(qpc, std::move(p))) {
                    chain.UpdateAverages(row.computed.metrics);
                }
            }
            AssertAreEqualWithinTolerance(10.0, chain.avgCPUDuration, kTolerance);
            AssertAreEqualWithinTolerance(7.0, chain.avgGPUDuration, kTolerance);
            AssertAreEqualWithinTolerance(10.0, chain.avgDisplayedTime, kTolerance);
        }

        // msGPUTime falls back to GPU busy time when the GPU start time is missing, as in the CSV.
        TEST_METHOD(PipelineWithoutGpuStartTimeUsesGpuBusyTime)
        {
            const pmon::util::QpcConverter qpc(10'000'000, 0);
            UnifiedSwapChain chain{};
            for (uint64_t i = 0; i < 8; ++i) {
                auto p = MakePresent(i);
                p.gpuStartTime = 0;
                p.displayed.PushBack({ FrameType::NotSet, p.presentStartTime + 80'000 });
                for (const auto& row : chain.ProcessPresent(qpc, std::move(p))) {
                    chain.UpdateAverages(row.computed.metrics);
                }
            }
            AssertAreEqualWithinTolerance(6.0, chain.avgGPUDuration, kTolerance);
        }

        // A swap chain with only generated frames has no CPU or GPU average to show.
        TEST_METHOD(PipelineWithOnlyGeneratedFramesKeepsCpuAndGpuAveragesAtZero)
        {
            const pmon::util::QpcConverter qpc(10'000'000, 0);
            UnifiedSwapChain chain{};
            size_t rowCount = 0;
            for (uint64_t i = 0; i < 8; ++i) {
                auto p = MakePresent(i);
                p.displayed.PushBack({ FrameType::Intel_XEFG, p.presentStartTime + 80'000 });
                for (const auto& row : chain.ProcessPresent(qpc, std::move(p))) {
                    chain.UpdateAverages(row.computed.metrics);
                    ++rowCount;
                }
            }
            Assert::IsTrue(rowCount > 0);
            AssertAreEqualWithinTolerance(0.0, chain.avgCPUDuration, kTolerance);
            AssertAreEqualWithinTolerance(0.0, chain.avgGPUDuration, kTolerance);
            AssertAreEqualWithinTolerance(10.0, chain.avgDisplayedTime, kTolerance);
        }

        TEST_METHOD(PipelineWithGeneratedFramesGivesCpuAndGpuAverages)
        {
            const pmon::util::QpcConverter qpc(10'000'000, 0);
            UnifiedSwapChain chain{};
            size_t generatedCount = 0;
            for (uint64_t i = 0; i < 8; ++i) {
                auto p = MakePresent(i);
                p.displayed.PushBack({ FrameType::Intel_XEFG, p.presentStartTime + 80'000 });
                p.displayed.PushBack({ FrameType::Application, p.presentStartTime + 130'000 });
                for (const auto& row : chain.ProcessPresent(qpc, std::move(p))) {
                    if (row.computed.metrics.frameType == FrameType::Intel_XEFG) {
                        ++generatedCount;
                    }
                    chain.UpdateAverages(row.computed.metrics);
                }
            }
            Assert::IsTrue(generatedCount > 0);
            AssertAreEqualWithinTolerance(10.0, chain.avgCPUDuration, kTolerance);
            AssertAreEqualWithinTolerance(7.0, chain.avgGPUDuration, kTolerance);
            AssertAreEqualWithinTolerance(5.0, chain.avgDisplayedTime, kTolerance);
        }
    };
}
