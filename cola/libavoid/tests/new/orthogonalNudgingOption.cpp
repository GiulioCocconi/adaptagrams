// Copyright (C) 2026 Giulio Cocconi.
// SPDX-License-Identifier: LGPL-2.1-or-later
#include "libavoid/libavoid.h"
#include <gtest/gtest.h>
using namespace Avoid;

TEST(Nudging, CanDisableWithoutLosingEndpointRepair) {
    Router router(OrthogonalRouting);
    EXPECT_TRUE(router.routingOption(performOrthogonalNudging));
    router.setRoutingOption(performOrthogonalNudging, false);
    auto *c = new ConnRef(&router, ConnEnd(Point(0, 0), ConnDirRight),
                          ConnEnd(Point(200, 100), ConnDirLeft));
    router.processTransaction();
    EXPECT_EQ(c->displayRoute().ps.front(), Point(0, 0));
    EXPECT_EQ(c->displayRoute().ps.back(), Point(200, 100));
}
