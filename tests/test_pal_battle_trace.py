import socket
import struct
import unittest

from tools.pal_battle_trace import sample


class ReadOnly:
    def __init__(self, data):
        self.data = data

    def sendall(self, request):
        length, = struct.unpack_from("<I", request)
        assert length == len(request)
        self.reply = bytearray()
        for opcode, addr in struct.iter_unpack("<BI", request[4:]):
            assert opcode == 2
            self.reply.extend(struct.pack("<I", self.data.get(addr, 0)))

    def recv(self, size, flags):
        assert flags == socket.MSG_WAITALL and size == len(self.reply) + 5
        return struct.pack("<IB", size, 0) + self.reply


class TraceTest(unittest.TestCase):
    def test_idle(self):
        self.assertEqual(sample(ReadOnly({0x307f2c: 7}), 0), (7, {"base": "0x0"}))

    def test_changed_slot(self):
        base = 0x900000
        lulu = base + 5 * 0xc50
        for delta in (0, 256):
            call = 0x0c0ad260 + delta // 4
            client = ReadOnly({0x307f2c+delta: 77, 0x662570+delta: base,
                               0x1b00000: 0x1b01620, 0x1b0169c: call,
                               lulu+0x254: 380, lulu+0x290: 370, lulu+0x294: 88,
                               lulu+0xab8: 0x050000ff, lulu+0xc4c: 0x1b00000})
            frame, state = sample(client, delta)
            self.assertEqual(frame, 77)
            self.assertEqual(state["5"], [370, 88, 5, "0x1b00000"])
            self.assertEqual(state["effect"], [78, hex(call)])
