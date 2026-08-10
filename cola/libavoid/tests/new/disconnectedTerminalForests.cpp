// Copyright (C) 2026 Giulio Cocconi.
// SPDX-License-Identifier: LGPL-2.1-or-later
#include "libavoid/libavoid.h"
#include <gtest/gtest.h>
using namespace Avoid;

TEST(Hyperedges, DisconnectedTerminalsLeaveNoPartialTree) {
    Router router(OrthogonalRouting);
    ConnEndList terminals{ConnEnd(Point(0, 0), ConnDirNone),
                          ConnEnd(Point(100, 0), ConnDirNone),
                          ConnEnd(Point(0, 100), ConnDirNone)};
    auto index =
        router.hyperedgeRerouter()->registerHyperedgeForRerouting(terminals);
    router.processTransaction();
    const auto result =
        router.hyperedgeRerouter()->newAndDeletedObjectLists(index);
    EXPECT_TRUE(result.newConnectorList.empty());
    EXPECT_TRUE(result.newJunctionList.empty());
}
