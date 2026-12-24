using UnityEditor;

public class CreateAssetBundles
{
    [MenuItem ("Tools/Build AssetBundles")]
    public static void BuildAllAssetBundles ()
    {
        BuildPipeline.BuildAssetBundles("../VainSabers/", BuildAssetBundleOptions.None, BuildTarget.StandaloneWindows);
    }

    [MenuItem("Tools/Build Quest AssetBundle")]
    public static void BuildQuestAssetBundle()
    {
        BuildPipeline.BuildAssetBundles(
            "../quest/VainSabersQuest/assets/",
            BuildAssetBundleOptions.ChunkBasedCompression,
            BuildTarget.Android
        );
    }

    public static void BuildAllTargetAssetBundles()
    {
        BuildAllAssetBundles();
        BuildQuestAssetBundle();
    }
}