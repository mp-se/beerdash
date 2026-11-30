Import("env")
import os
import shutil

# Copies the firmware and partition table to bin/ so they can be flashed without a build environment.
# Name mapping: <pio environment> -> <suffix used for the files in bin/>
BIN_NAMES = {
    "beerdash-epd397": "32s3-epd397",
}


def after_build(source, target, env):
    print("Executing custom step ")
    launch_dir = env.GetLaunchDir()
    name = env.get("PIOENV")

    suffix = BIN_NAMES.get(name)
    if suffix is None:
        return

    os.makedirs(launch_dir + "/bin", exist_ok=True)

    for src, dst in (("firmware.bin", "firmware"), ("partitions.bin", "partitions")):
        source = launch_dir + "/.pio/build/" + name + "/" + src
        target = launch_dir + "/bin/" + dst + suffix + ".bin"
        print("Copy file : " + source + " -> " + target)
        shutil.copyfile(source, target)


print("Adding custom build step (copy firmware): ")
env.AddPostAction("buildprog", after_build)
