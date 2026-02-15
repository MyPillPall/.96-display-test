# Pre-build: copy project User_Setup.h into TFT_eSPI library so the correct setup is used.
import os
Import("env")

proj = env["PROJECT_DIR"]
env_name = env.get("PIOENV", "esp32s3")
tft_espi_path = os.path.join(proj, ".pio", "libdeps", env_name, "TFT_eSPI", "User_Setup.h")
src = os.path.join(proj, "User_Setup.h")
if os.path.isfile(src):
    with open(src, "r", encoding="utf-8") as f:
        content = f.read()
    os.makedirs(os.path.dirname(tft_espi_path), exist_ok=True)
    with open(tft_espi_path, "w", encoding="utf-8") as f:
        f.write(content)
    print("Copied User_Setup.h into TFT_eSPI library")
else:
    print("Warning: User_Setup.h not found in project dir")
