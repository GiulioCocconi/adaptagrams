// Copyright (C) 2026 Giulio Cocconi.
// SPDX-License-Identifier: LGPL-2.1-or-later
#include "libavoid/libavoid.h"
#include <gtest/gtest.h>
using namespace Avoid;
TEST(RoutingGeometryPolicies, GeometryPoliciesAreExplicitOptIns) {
    Router router(OrthogonalRouting);
    EXPECT_FALSE(router.routingOption(preserveOrthogonalRouteEndpoints));
    EXPECT_FALSE(router.routingOption(centerFacingTerminalDoglegs));
    router.setRoutingOption(preserveOrthogonalRouteEndpoints, true);
    router.setRoutingOption(centerFacingTerminalDoglegs, true);
    auto *c = new ConnRef(&router, ConnEnd(Point(20, 20), ConnDirDown),
                          ConnEnd(Point(80, 100), ConnDirUp));
    router.processTransaction();
    const std::vector<Point> expected{Point(20, 20), Point(20, 60),
                                      Point(80, 60), Point(80, 100)};
    EXPECT_EQ(c->displayRoute().ps, expected);
}
