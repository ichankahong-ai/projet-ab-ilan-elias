#include "pch.h"
#include <Game.h>
#include "ObjectPool.h"

// P01
TEST(Pool, CapacityLimit)
{
    ObjectPool<int, 3> pool;

    const EntityId a = pool.create(10);
    const EntityId b = pool.create(20);
    const EntityId c = pool.create(30);
    const EntityId d = pool.create(40);

    EXPECT_FALSE(a.isNull());
    EXPECT_FALSE(b.isNull());
    EXPECT_FALSE(c.isNull());
    EXPECT_TRUE(d.isNull());
    EXPECT_EQ(pool.get(d), nullptr);

    ASSERT_NE(pool.get(a), nullptr);
    ASSERT_NE(pool.get(b), nullptr);
    ASSERT_NE(pool.get(c), nullptr);
    EXPECT_EQ(*pool.get(a), 10);
    EXPECT_EQ(*pool.get(b), 20);
    EXPECT_EQ(*pool.get(c), 30);
    EXPECT_EQ(pool.size(), 3);
    EXPECT_TRUE(pool.full());
}