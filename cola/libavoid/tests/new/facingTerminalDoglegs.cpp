// Copyright (C) 2026 Giulio Cocconi.
// SPDX-License-Identifier: LGPL-2.1-or-later
#include "libavoid/libavoid.h"
#include <gtest/gtest.h>
using namespace Avoid;

TEST(Doglegs, FacingTerminalsCenterInClearChannel) {
    Router router(OrthogonalRouting);
    router.setRoutingOption(preserveOrthogonalRouteEndpoints, true);
    router.setRoutingOption(centerFacingTerminalDoglegs, true);
    router.setRoutingParameter(idealNudgingDistance, 10);
    auto *connection = new ConnRef(&router, ConnEnd(Point(20, 20), ConnDirDown),
                                   ConnEnd(Point(80, 100), ConnDirUp));
    router.processTransaction();
    std::vector<Point> expected{Point(20, 20), Point(20, 60), Point(80, 60),
                                Point(80, 100)};
    EXPECT_EQ(connection->displayRoute().ps, expected);
}
TEST(Doglegs, CenteringDoesNotCrossObstacle) {
    Router router(OrthogonalRouting);
    router.setRoutingOption(preserveOrthogonalRouteEndpoints, true);
    router.setRoutingOption(centerFacingTerminalDoglegs, true);
    Rectangle polygon(Point(40, 50), Point(60, 70));
    new ShapeRef(&router, polygon);
    auto *c = new ConnRef(&router, ConnEnd(Point(20, 20), ConnDirDown),
                          ConnEnd(Point(80, 100), ConnDirUp));
    router.processTransaction();
    const auto &r = c->displayRoute();
    for (size_t i = 1; i < r.size(); ++i) {
        auto a = r.ps[i - 1], b = r.ps[i];
        if (a.y == b.y)
            EXPECT_FALSE(a.y > 50 && a.y < 70 && std::min(a.x, b.x) < 60 &&
                         std::max(a.x, b.x) > 40);
        else
            EXPECT_FALSE(a.x > 40 && a.x < 60 && std::min(a.y, b.y) < 70 &&
                         std::max(a.y, b.y) > 50);
    }
}
