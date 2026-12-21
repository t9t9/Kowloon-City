extends SceneTree

# Emit the credits compiled into the exact editor version used for this build.
func _initialize() -> void:
    var args := OS.get_cmdline_user_args()
    var out := FileAccess.open(args[0], FileAccess.WRITE)
    if not out:
        quit(1)
        return
    out.store_line("Godot Engine " + Engine.get_version_info().string + "  https://godotengine.org")
    out.store_line(Engine.get_license_text())
    out.store_line("godot-cpp 10.0.1  https://github.com/godotengine/godot-cpp")
    out.store_line(FileAccess.get_file_as_string(args[1]))
    for item in Engine.get_copyright_info():
        out.store_line(item.name)
        for part in item.parts:
            for line in part.copyright:
                out.store_line("Copyright " + line)
            out.store_line(part.license)
    var licenses := Engine.get_license_info()
    for name in licenses:
        out.store_line(name)
        out.store_line(licenses[name])
    out.close()
    quit()
