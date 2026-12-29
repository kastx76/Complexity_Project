#pragma once
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#define ASSERT_TRUE(cond) \
    do { \
        if (!(cond)) { \
            std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                      << " -> Condition failed: " #cond "\n"; \
            std::exit(1); \
        } \
    } while (0)

#define ASSERT_EQ(a, b) \
    do { \
        if ((a) != (b)) { \
            std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                      << " -> Expected " << (b) << ", got " << (a) << "\n"; \
            std::exit(1); \
        } \
    } while (0)

#define ASSERT_NEAR(a, b, eps) \
    do { \
        if (std::fabs((a) - (b)) > (eps)) { \
            std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ \
                      << " -> Expected ~" << (b) << ", got " << (a) << "\n"; \
            std::exit(1); \
        } \
    } while (0)
