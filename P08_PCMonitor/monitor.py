"""Send total CPU/memory utilization to a USB-connected desk meter."""
import argparse
import time
import psutil
import serial


def sample():
    cpu = round(psutil.cpu_percent(interval=1))
    ram = round(psutil.virtual_memory().percent)
    return f"PC,{cpu},{ram}\n".encode("ascii")


def main():
    parser = argparse.ArgumentParser(description="ESP32 电脑性能监视器")
    parser.add_argument("port", help="例如 COM16")
    port = parser.parse_args().port
    while True:
        try:
            with serial.Serial(port, 115200, write_timeout=2) as link:
                time.sleep(2)
                while True:
                    data = sample()
                    link.write(data)
                    print(data.decode().strip(), flush=True)
        except serial.SerialException as exc:
            print(f"串口不可用，3 秒后重试。{exc}")
            time.sleep(3)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
