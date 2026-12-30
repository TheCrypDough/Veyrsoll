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
    if library.does_asset_exist(path):
        return library.load_asset(path)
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
    if hasattr(u.TexturePowerOfTwoSetting, "RESIZE_TO_POWER_OF_TWO"):
        tex.set_editor_property("power_of_two_mode", u.TexturePowerOfTwoSetting.RESIZE_TO_POWER_OF_TWO)
    library.save_asset(path)
    return tex

def material(name, tex=None, glow=0., lit=True, gloss=0.58, relief=0., metal=0., cutout=False):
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
    if cutout:
        mat.set_editor_property('blend_mode', u.BlendMode.BLEND_MASKED)
        mat.set_editor_property('opacity_mask_clip_value', .32)
        if not graph.connect_material_property(sample, "A", u.MaterialProperty.MP_OPACITY_MASK):
            raise RuntimeError("Foliage alpha")
    if relief:
        # Sample the same atlas for high-frequency surface relief. Derivatives
        # change the chosen mip level with distance, avoiding a distant shimmer.
        coord = expression('TextureCoordinate', -1190, 850)
        source = expression('TextureObject', -1190, 518, texture=tex)
        names = []
        for value in ["LayerTex", "St"]:
            item = u.CustomInput()
            item.set_editor_property('input_name', value)
            names.append(item)
        code = """
float2 delta = float2(0.00086,0);
float3 lum = float3(0.2126,0.7152,0.0722);
float3 px = Texture2DSample(LayerTex, LayerTexSampler, St + delta.xy).rgb;
float3 nx = Texture2DSample(LayerTex, LayerTexSampler, St - delta.xy).rgb;
float3 py = Texture2DSample(LayerTex, LayerTexSampler, St + delta.yx).rgb;
float3 ny = Texture2DSample(LayerTex, LayerTexSampler, St - delta.yx).rgb;
float2 g = float2(dot(nx-px,lum),dot(ny-py,lum));
return normalize(float3(g * AMPLITUDE,1.0));
""".replace('AMPLITUDE', str(float(relief)))
        node = expression('Custom',-610,570,inputs=names,output_type=u.CustomMaterialOutputType.CMOT_FLOAT3,
                          description='Local surface relief',code=code)
        wire(source, node, "LayerTex")
        wire(coord, node, "St")
        prop(node, "NORMAL")
    if metal:
        prop(expression('Constant',-370,342,r=metal),"METALLIC")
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

def missing(name):
    return not library.does_asset_exist(folder+"/"+name)

if missing("Patina"):
    material("Patina",glow=.054)
if missing("Lacquer"):
    material("Lacquer",texture("Surfaces"),glow=.107,gloss=.53,relief=1.55)
if missing("Leaded"):
    material("Leaded",texture("Windows"),glow=1.72,gloss=.32)
if missing("Filament"):
    material("Filament",glow=8.4,lit=False)
if missing("Beyond"):
    material("Beyond",texture("Workshop"),glow=1.8,lit=False)
if missing("Balsam"):
    material("Balsam", texture("Sprig"),glow=.28,gloss=.67,cutout=True)
if missing("Brasswork"):
    material("Brasswork", texture("Gilt"),glow=.19,gloss=.31,relief=.93,metal=.48)
if missing("Drifts"):
    material("Drifts", texture("Grain"),glow=.21,gloss=.72,relief=1.45)
if missing("Pavement"):
    material("Pavement", texture("Grain"),glow=.16,gloss=.35,relief=2.4,metal=.13)
for sheet in ("Principals", "Neighbours", "Sitters"):
    if missing("Skin"+sheet):
        material("Skin"+sheet,texture(sheet),glow=.44,gloss=.61,relief=.24)
if missing("Clothing"):
    material("Clothing",texture("Brocade"),glow=.22,gloss=.67,relief=1.25)
if missing("Curls"):
    material("Curls",texture("Locks"),glow=.21,gloss=.63,cutout=True)
if missing("WashInks"):
    material("WashInks",texture("Wash"),glow=.61,gloss=.86,relief=.47)
if missing("Porcelain"):
    material("Porcelain",texture("Masques"),glow=.56,gloss=.21,relief=.51,metal=.08)
u.log("VEYS_MATERIALS_READY")
