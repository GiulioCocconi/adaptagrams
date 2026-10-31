// Copyright (C) 2026 Giulio Cocconi.
// SPDX-License-Identifier: LGPL-2.1-or-later
#include "libavoid/libavoid.h"
#include <gtest/gtest.h>
using namespace Avoid;

std::vector<std::vector<Point>> gridRoutes() {
    Router router(OrthogonalRouting);
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x) {
            Rectangle shape(Point(x * 100, y * 100),
                            Point(x * 100 + 40, y * 100 + 40));
            new ShapeRef(&router, shape);
        }
    std::vector<ConnRef *> connectors;
    for (int y = 0; y < 8; ++y)
        connectors.push_back(
            new ConnRef(&router, ConnEnd(Point(-20, y * 100 + 60)),
                        ConnEnd(Point(900, (7 - y) * 100 + 60))));
    router.processTransaction();
    std::vector<std::vector<Point>> result;
    for (auto *c : connectors) {
        EXPECT_TRUE(c->hasValidRoute());
        result.push_back(c->displayRoute().ps);
    }
    return result;
}
TEST(Visibility, DenseGridRetainsDeterministicRoutes) {
    EXPECT_EQ(gridRoutes(), gridRoutes());
}
