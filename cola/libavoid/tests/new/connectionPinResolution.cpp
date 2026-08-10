// Copyright (C) 2026 Giulio Cocconi.
// SPDX-License-Identifier: LGPL-2.1-or-later
#include "libavoid/libavoid.h"
#include <gtest/gtest.h>
using namespace Avoid;

TEST(Pins, SoleClassPinResolvesBeforeRouting) {
    Router router(OrthogonalRouting);
    Rectangle polygon(Point(0, 0), Point(100, 100));
    auto *shape = new ShapeRef(&router, polygon);
    auto *pin =
        new ShapeConnectionPin(shape, 1, 100, 25, false, 0, ConnDirRight);
    pin->setExclusive(false);
    ConnEnd end(shape, 1);
    EXPECT_EQ(end.position(), Point(100, 25));
    EXPECT_EQ(end.directions(), ConnDirRight);
    new ShapeConnectionPin(shape, 1, 100, 75, false, 0, ConnDirRight);
    EXPECT_EQ(end.position(), shape->position());
}
