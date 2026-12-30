"""Rebuild the display's materials from original atlases using Unreal 5.9."""
import os
import unreal as u

tools = u.AssetToolsHelpers.get_asset_tools()
library = u.EditorAssetLibrary
graph = u.MaterialEditingLibrary
folder = "/Game/Display"
root = u.Paths.convert_relative_path_to_full(u.Paths.project_dir())

def texture(name):
    path = folder + "/" + name
    if not library.does_asset_exist(path):
        task = u.AssetImportTask()
        for field, value in dict(filename=os.path.join(root, "Art", name+".png"),
                                 destination_path=folder, automated=True, save=True,
                                 replace_existing=False).items():
            task.set_editor_property(field, value)
        tools.import_asset_tasks([task])
    tex = library.load_asset(path)
    if not tex:
        raise RuntimeError("Texture unavailable " + name)
    # All source files sit in Art/ under the texture's name.
    if not u.DisplayWorkflow.prepare_texture(tex):
        raise RuntimeError("Can't detach machine-specific import history from " + name)
    tex.set_editor_property("never_stream", True)
    library.save_asset(path)
    return tex

def material(name, tex=None, glow=0., lit=True, gloss=0.58):
    path = folder+"/"+name
    mat = library.load_asset(path) if library.does_asset_exist(path) else tools.create_asset(name, folder, u.Material, u.MaterialFactoryNew())
    graph.delete_all_material_expressions(mat)
    mat.set_editor_property('two_sided', True)
    if not lit:
        mat.set_editor_property('shading_model', u.MaterialShadingModel.MSM_UNLIT)
    def expression(t, x, y, **kwargs):
        node=graph.create_material_expression(mat, getattr(u,'MaterialExpression'+t), x, y)
        for key,val in kwargs.items():
            node.set_editor_property(key,val)
        return node
    def prop(node,field):
        if not graph.connect_material_property(node,"",getattr(u.MaterialProperty,"MP_"+field)):
            raise RuntimeError(field)
    def wire(a,b,key):
        if not graph.connect_material_expressions(a,'',b,key):
            raise RuntimeError(key)
    colour=expression('VertexColor',-1110,-45)
    output=colour
    if tex:
        sample=expression('TextureSample',-1120,165,texture=tex)
        output=expression('Multiply',-790,24)
        wire(sample,output,'A')
        wire(colour,output,'B')
    if lit:
        prop(output,"BASE_COLOR")
        prop(expression('Constant',-370,220,r=gloss),"ROUGHNESS")
    if glow:
        scale=expression('Multiply',-380,35,const_b=glow)
        wire(output,scale,'A')
        prop(scale,'EMISSIVE_COLOR')
    graph.recompile_material(mat)
    if not library.save_asset(path,False):
        raise RuntimeError(path)

material("Patina",glow=.054)
material("Lacquer",texture("Surfaces"),glow=.11,gloss=.42)
material("Leaded",texture("Windows"),glow=3.4,gloss=.29)
material("Filament",glow=13.,lit=False)
material("Beyond",texture("Workshop"),glow=1.8,lit=False)
u.log("VEYS_MATERIALS_READY")
