// Copyright (C) 2026 Giulio Cocconi.
// SPDX-License-Identifier: LGPL-2.1-or-later
#include "libavoid/libavoid.h"
#include <gtest/gtest.h>
using namespace Avoid;

TEST(Endpoints, ExactPinCoordinatesSurviveNudging) {
    Router router(OrthogonalRouting);
    router.setRoutingOption(preserveOrthogonalRouteEndpoints, true);
    router.setRoutingOption(centerFacingTerminalDoglegs, true);
    router.setRoutingOption(nudgeOrthogonalSegmentsConnectedToShapes, true);
    Rectangle first(Point(160, -40), Point(260, 40));
    Rectangle second(Point(200, 40), Point(340, 220));
    auto *a = new ShapeRef(&router, first);
    auto *b = new ShapeRef(&router, second);
    new ShapeConnectionPin(a, 1, 50, 60, false, 0, ConnDirDown);
    new ShapeConnectionPin(b, 2, 40, 20, false, 0, ConnDirUp);
    auto *connection = new ConnRef(&router, ConnEnd(a, 1), ConnEnd(b, 2));
    ASSERT_TRUE(router.processTransaction());
    const auto &route = connection->displayRoute();
    ASSERT_GE(route.size(), 2u);
    EXPECT_EQ(route.ps.front(), Point(210, 20));
    EXPECT_EQ(route.ps.back(), Point(240, 60));
    for (size_t i = 1; i < route.size(); ++i)
        EXPECT_TRUE(route.ps[i - 1].x == route.ps[i].x ||
                    route.ps[i - 1].y == route.ps[i].y);
}
