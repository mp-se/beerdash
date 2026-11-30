Import("env", "projenv")
import os


def get_build_flag_value(flag_name):
    build_flags = env.ParseFlags(env['BUILD_FLAGS'])
    flags_with_value_list = [build_flag for build_flag in build_flags.get('CPPDEFINES') if type(build_flag) == list]
    defines = {k: v for (k, v) in flags_with_value_list}
    return defines.get(flag_name)


def after_build(source, target, env):
    launch_dir = env.GetLaunchDir()
    os.makedirs(launch_dir + "/bin", exist_ok=True)

    target = launch_dir + "/bin/version.json"
    ver = get_build_flag_value("CFG_APPVER")

    print("Creating version.json")
    with open(target, "w") as f:
        f.write("{ \"project\":\"beerdash\", \"version\":" + ver + ", ")
        f.write(" \"html\": [ ] }")


print("Adding custom build step (create json):")
env.AddPostAction("buildprog", after_build)
