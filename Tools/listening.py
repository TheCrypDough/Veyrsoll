"""Import local mixdowns when authoring. Cooked projects load only SoundWaves."""
from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir())) / "CueStaging"
tools = u.AssetToolsHelpers.get_asset_tools()
library = u.EditorAssetLibrary
folder = "/Game/Listening"
for name in ["WinterScore", "WorkshopAir", "Boot0", "Boot1", "Boot2", "Boot3",
             "HandPress", "ShadowSwell", "Departure"]:
    path = folder + "/" + name
    if library.does_asset_exist(path):
        continue
    source = root / (name + ".wav")
    if not source.is_file():
        raise FileNotFoundError(source.name)
    task = u.AssetImportTask()
    for field, value in dict(filename=str(source), destination_path=folder, automated=True,
                             replace_existing=False, save=False).items():
        task.set_editor_property(field, value)
    tools.import_asset_tasks([task])
    asset = library.load_asset(path)
    if not asset or not u.DisplayWorkflow.prepare_recording(asset):
        raise RuntimeError("Cannot prepare " + name)
    asset.set_editor_property("looping", name == "WorkshopAir")
    asset.set_editor_property("compression_quality", 80 if name == "WinterScore" else 70)
    if not library.save_asset(path, False):
        raise RuntimeError("Cannot save " + name)
u.log("VEYS_SOUND_READY")
