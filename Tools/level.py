"""Create the small editable entry level once, leaving existing maps alone."""
import unreal as u

target = "/Game/Maps/Dhorvess"
library = u.EditorAssetLibrary
if not library.does_asset_exist(target):
    editor = u.get_editor_subsystem(u.EditorActorSubsystem)
    maps = u.EditorLoadingAndSavingUtils
    world = maps.new_blank_map(False)
    anchor = editor.spawn_actor_from_class(u.DhorvessPreview, u.Vector(0, 0, 0))
    anchor.set_actor_label("Dhorvess | street preview")
    start = editor.spawn_actor_from_class(u.PlayerStart, u.Vector(-277, 4, 96))
    start.set_actor_label("North face of the fare press")
    if not maps.save_map(world, target):
        raise RuntimeError("Could not save the entry level")
if not library.does_asset_exist(target):
    raise RuntimeError("Entry level missing")
u.log("VEYS_LEVEL_READY")
