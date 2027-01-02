#include "map_interpolation.hpp"
#include "interpolation_cadence.hpp"
#include "pose_interpolation.hpp"

#include <cstdio>
#include <limits>

#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #test); return 1; } } while (false)

int main() {
    using namespace fe10::map_view;
    using fe10::interpolation::schedule;
    CHECK(!schedule(0, 3).count && !schedule(89, 3).count && !schedule(241, 3).count);
    // Compare every deadline against the absolute clock over a complete
    // cycle. Include skipped intervals, off-grid endpoints and 4-sample ticks.
    for (unsigned hz = 90; hz <= 240; ++hz) {
        const unsigned expected = hz % 60 == 0 ? 1000 * hz : 1001 * hz;
        unsigned total = 0;
        for (unsigned tick = 1; tick <= 60000; ++tick) {
            const auto plan = schedule(hz, tick);
            CHECK(plan.count && plan.count <= plan.capacity);
            CHECK(std::abs(double(plan.periodNs) - 1001000000000. / expected) <= .501);
            for (unsigned i = 0; i < plan.count; ++i) {
                const double position = tick - 1 + .25 * plan.quarters[i];
                CHECK(plan.quarters[i] > 0 && plan.quarters[i] < 4);
                ++total;
                CHECK(std::abs(position - 60000. * total / expected) < 1e-6);
            }
            if (plan.endpoint) {
                ++total;
                CHECK(60000ULL * total == std::uint64_t(tick) * expected);
            }
        }
        CHECK(total == expected);
        CHECK(schedule(hz, 60000ULL * 100000 + 37).quarters == schedule(hz, 37).quarters);
    }
    CHECK(schedule(120, 1).count == 1 && schedule(120, 1).quarters[0] == 2);
    CHECK(schedule(240, 1).count == 3 && schedule(240, 1).quarters[2] == 3);
    const Sample base{{{1, 0, 0, -5}, {0, 1, 0, -3}, {0, 0, 1, 0}}, {0, 1, 0, 1, 0, 1, 1}};
    float delta[3][4]{};
    CHECK(!cameraDelta(base, base, delta, 2));
    // A stationary camera still produces an extra picture when a model moves.
    CHECK(cameraDelta(base, base, delta, 2, true));
    CHECK(delta[0][0] == 1 && delta[0][3] == 0 && delta[1][3] == 0 && delta[2][3] == 0);
    Motion motion;
    int actor, mesh, other;
    auto model = base;
    CHECK(!motion.sample(1, &actor, &mesh, 1, model.view));
    model.view[0][3] += .25f;
    model.view[2][3] -= .125f;
    CHECK(motion.sample(2, &actor, &mesh, 1, model.view));
    CHECK(motion.offset[0] == -.125f && motion.offset[1] == 0 && motion.offset[2] == .0625f);
    CHECK(motion.sample(2, &actor, &mesh, 1, model.view)); // a second material layer
    CHECK(motion.offset[0] == -.125f);
    CHECK(!motion.sample(3, &actor, &mesh, 1, model.view));
    CHECK(!motion.sample(5, &actor, &mesh, 1, base.view)); // missing frame
    CHECK(!motion.sample(6, &actor, &mesh, 2, model.view)); // slot reuse
    CHECK(!motion.sample(7, &actor, &other, 2, base.view)); // changed mesh
    CHECK(!motion.sample(8, &other, &other, 2, model.view));
    model.view[0][3] += 3;
    CHECK(!motion.sample(9, &other, &other, 2, model.view)); // warp
    model.view[0][3] = std::numeric_limits<float>::quiet_NaN();
    CHECK(!motion.sample(10, &other, &other, 2, model.view));

    // A translated root must rotate about its own pivot. A disabled pose
    // path, an abrupt half-turn and a singular root still retain translation.
    const float stand[3][4]{{1,0,0,5}, {0,1,0,1}, {0,0,1,0}};
    const float quarterTurn[3][4]{{0,0,1,5.5f}, {0,1,0,1}, {-1,0,0,0}};
    Motion pivot;
    CHECK(!pivot.sample(0, &actor, &mesh, 1, stand));
    CHECK(pivot.sample(1, &actor, &mesh, 1, quarterTurn) && pivot.turning);
    for (unsigned phase : {1u, 2u, 3u}) {
        const auto m = fe10::pose::compose(pivot.correction(phase), pivot.root);
        CHECK(std::abs(m.m[0][3] - (5.f + phase * .125f)) < 1e-5f);
        CHECK(std::abs(m.m[0][0] - std::cos(phase * .39269908f)) < 1e-5f);
        const auto flat = pivot.correction(phase, false);
        CHECK(flat.m[0][0] == 1 && flat.m[0][3] == (phase - 4.f) * .125f);
    }
    for (float phase : {.001f, .37f, 1.2480853f, 2.9130869f, 3.999f}) {
        const auto m = fe10::pose::compose(pivot.correction(phase), pivot.root);
        CHECK(std::abs(m.m[0][0] - std::cos(phase * .39269908f)) < 1e-5f);
        CHECK(std::abs(m.m[2][0] + std::sin(phase * .39269908f)) < 1e-5f);
        CHECK(std::abs(m.m[0][3] - (5.f + phase * .125f)) < 1e-5f);
    }
    const float flip[3][4]{{0,0,-1,6}, {0,1,0,1}, {1,0,0,0}};
    CHECK(pivot.sample(2, &actor, &mesh, 1, flip));
    CHECK(pivot.correction(2).m[0][0] == 1 && pivot.correction(2).m[0][3] == -.25f);
    const float singular[3][4]{{0,0,0,6.5f}, {0,1,0,1}, {1,0,0,0}};
    CHECK(pivot.sample(3, &actor, &mesh, 1, singular));
    CHECK(pivot.correction(2).m[0][0] == 1 && pivot.correction(2).m[0][3] == -.25f);
    CHECK(!pivot.sample(4, &actor, &mesh, 2, quarterTurn) && !pivot.turning);

    Sample next = base;
    next.view[0][3] -= 1;
    CHECK(cameraDelta(base, next, delta, 2));
    CHECK(delta[0][3] == .5f && delta[1][3] == 0 && delta[2][3] == 0);
    CHECK(cameraDelta(next, base, delta, 2) && delta[0][3] == -.5f);

    CHECK(cameraDelta(base, next, delta, 1) && delta[0][3] == .75f);
    CHECK(cameraDelta(base, next, delta, 3) && delta[0][3] == .25f);

    // Rotate about the same camera centre. V_half * inverse(V_now) must not translate.
    const float a = .16f;
    const float c = std::cos(a), s = std::sin(a);
    next = base;
    next.view[0][0] = next.view[2][2] = c;
    next.view[0][2] = s;
    next.view[2][0] = -s;
    next.view[0][3] = -5*c;
    next.view[2][3] = 5*s;
    CHECK(cameraDelta(base, next, delta, 2));
    CHECK(std::fabs(delta[0][0] - std::cos(a/2)) < 1e-6f);
    CHECK(std::fabs(delta[0][2] + std::sin(a/2)) < 1e-6f);
    CHECK(std::fabs(delta[0][3]) < 1e-6f && std::fabs(delta[2][3]) < 1e-6f);

    for (unsigned phase : {1u, 2u, 3u}) {
        CHECK(cameraDelta(base, next, delta, phase));
        const float angle = a * (4 - phase) / 4;
        CHECK(std::fabs(delta[0][0] - std::cos(angle)) < 1e-6f);
        CHECK(std::fabs(delta[0][2] + std::sin(angle)) < 1e-6f);
        CHECK(std::fabs(delta[0][3]) < 1e-6f && std::fabs(delta[2][3]) < 1e-6f);
    }
    next.view[0][0] = next.view[2][2] = -1;
    CHECK(!cameraDelta(base, next, delta, 2));
    next = base;
    next.view[1][3] += 3;
    CHECK(!cameraDelta(base, next, delta, 2));
    CHECK(!cameraDelta(base, next, delta, 2, true));
    next.view[1][3] -= 2;
    next.projection[0] = 1;
    CHECK(!cameraDelta(base, next, delta, 2));
    next.projection[0] = 0;
    next.projection[1] = 2;
    CHECK(!cameraDelta(base, next, delta, 2));
    next.projection[1] = 1;
    next.view[0][3] = std::numeric_limits<float>::quiet_NaN();
    CHECK(!cameraDelta(base, next, delta, 2));
    // A rotating parent should not shorten a child's fixed two-unit arm.
    using namespace fe10::pose;
    const Matrix id{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};
    const Matrix turn{{{0,-1,0,4},{1,0,0,0},{0,0,1,0}}};
    Matrix arm = id, bind = id;
    arm.m[0][3] = 2;
    bind.m[0][3] = -1;
    const Matrix from[]{arm, id}, to[]{compose(turn, arm), turn};
    std::vector<Joint> joints{{1, 0, id}, {-1, 0, id}};
    std::vector<Matrix> skin(2), world;
    CHECK(palette(joints, from, to, skin, world, 2));
    CHECK(std::abs(skin[0].m[0][3] - 2 - std::sqrt(2.f)) < 1e-5f);
    CHECK(std::abs(skin[0].m[1][3] - std::sqrt(2.f)) < 1e-5f);
    for (unsigned phase : {1u, 2u, 3u}) {
        CHECK(palette(joints, from, to, skin, world, phase));
        const float angle = phase * std::acos(-1.f) / 8;
        CHECK(std::abs(skin[0].m[0][3] - phase - 2*std::cos(angle)) < 1e-5f);
        CHECK(std::abs(skin[0].m[1][3] - 2*std::sin(angle)) < 1e-5f);
    }
    joints[0] = {1, 2, bind};
    CHECK(palette(joints, from, to, skin, world, 2));
    CHECK(std::abs(skin[0].m[1][3] - std::sqrt(.5f)) < 1e-5f);
    joints[1].parent = 0;
    CHECK(!palette(joints, from, to, skin, world, 2));
    Matrix scaled = id, inv;
    scaled.m[0][0] = 3;
    CHECK(interpolate(id, scaled, 2).m[0][0] == 2);
    CHECK(std::abs(interpolate(id, scaled, 1).m[0][0] - 1.5f) < 1e-6f);
    CHECK(std::abs(interpolate(id, scaled, 3).m[0][0] - 2.5f) < 1e-6f);
    CHECK(inverse(scaled, inv));
    CHECK(compose(inv, scaled).m[0][0] == 1);
    CHECK(!inverse(Matrix{}, inv));
    return 0;
}
