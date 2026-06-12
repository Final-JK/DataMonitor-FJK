#include <gtest/gtest.h>
#include "../../DataMonitor/src/repository/SampleRepository.h"

TEST(SampleRepositoryTest, LoadFromFile) {
    SampleRepository repo("../../data/samples.json");
    const auto& samples = repo.getAll();

    ASSERT_EQ(samples.size(), 5u);
    EXPECT_EQ(samples[0].id,    "S-001");
    EXPECT_EQ(samples[0].name,  "실리콘 웨이퍼-8인치");
    EXPECT_EQ(samples[0].stock, 480);
    EXPECT_DOUBLE_EQ(samples[0].yield, 0.92);
}

TEST(SampleRepositoryTest, MissingFileReturnsEmpty) {
    SampleRepository repo("nonexistent.json");
    EXPECT_TRUE(repo.getAll().empty());
}
