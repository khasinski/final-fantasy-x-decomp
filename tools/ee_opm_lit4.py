"""The magazine demo's unreferenced angle-normalization literal pools."""
import struct


def initializers():
    # Match the single-precision constants in common.h's angle checks.
    # Each inline expansion retains its own constants in compiler order.
    pi = 3.141592
    turn = 2 * pi
    limit = 10 * turn
    bounds = (limit, -limit)
    wrap = (-pi, turn)

    # These three layouts also occur in the linked pools of sg_rotation,
    # ch_neck and sg_player respectively.
    normal = (pi, *bounds, turn, *wrap)
    quarter_turn = (pi / 2, *bounds, pi, turn, *wrap)
    repeated_pi = (pi, *bounds, turn, pi, *wrap)
    values = (normal * 5 + quarter_turn * 2 +
              (normal * 2 + repeated_pi) * 2 + (normal + repeated_pi) * 2)
    yield ".lit4", 0x567524, struct.pack(f"<{len(values)}f", *values), "opm_angles"
