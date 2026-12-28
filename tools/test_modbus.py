import sys
import serial

def crc(data):
    c=0xffff
    for b in data:
        c^=b
        for _ in range(8):
            c=(c>>1)^0xa001 if c&1 else c>>1
    return c.to_bytes(2,"little")

def exchange(port, payload, expected):
    frame=bytes(payload)
    port.write(frame+crc(frame))
    reply=port.read(expected)
    if len(reply)!=expected or crc(reply)!=b"\x00\x00":
        raise RuntimeError(f"Bad response: {reply.hex()}")
    print(reply.hex(" "))
    return reply

with serial.Serial(sys.argv[1] if len(sys.argv)>1 else "/dev/ttyACM0",115200,timeout=1) as s:
    exchange(s,[1,6,0,0,0,42],8)
    r=exchange(s,[1,3,0,0,0,1],7)
    assert r[:5]==bytes([1,3,2,0,42])
    print("PASS")
