#if UNITY_EDITOR
using UnityEditor;
using UnityEditor.SceneManagement;
using UnityEngine;
using UnityEngine.SceneManagement;
using TorNado;

namespace TorNado.Editor
{
    public static class CreatePrototypeScene
    {
        [MenuItem("TorNado/Create Arizona Prototype Scene")]
        public static void Create()
        {
            Scene scene = EditorSceneManager.NewScene(NewSceneSetup.EmptyScene, NewSceneMode.Single);
            RenderSettings.ambientLight = new Color(0.52f, 0.48f, 0.42f);
            GameObject ground = GameObject.CreatePrimitive(PrimitiveType.Plane);
            ground.name = "Sonoran Desert Ground";
            ground.transform.localScale = new Vector3(30f, 1f, 30f);
            ground.GetComponent<Renderer>().sharedMaterial = Material(new Color(0.58f, 0.39f, 0.24f));

            GameObject station = GameObject.CreatePrimitive(PrimitiveType.Cube);
            station.name = "Weather Station Blockout";
            station.transform.position = new Vector3(0f, 2f, 0f);
            station.transform.localScale = new Vector3(12f, 4f, 10f);
            station.GetComponent<Renderer>().sharedMaterial = Material(new Color(0.67f, 0.54f, 0.39f));

            GameObject upper = GameObject.CreatePrimitive(PrimitiveType.Cube);
            upper.name = "Upper Observation Floor";
            upper.transform.position = new Vector3(0f, 5.2f, 0f);
            upper.transform.localScale = new Vector3(9f, 2.4f, 7f);
            upper.GetComponent<Renderer>().sharedMaterial = Material(new Color(0.48f, 0.42f, 0.33f));

            GameObject player = new GameObject("Alex Feedman - Player");
            player.transform.position = new Vector3(0f, 1.1f, -12f);
            CharacterController cc = player.AddComponent<CharacterController>();
            cc.height = 1.8f;
            cc.center = new Vector3(0f, 0.9f, 0f);
            GameObject cameraObject = new GameObject("Player Camera");
            cameraObject.tag = "MainCamera";
            cameraObject.transform.SetParent(player.transform);
            cameraObject.transform.localPosition = new Vector3(0f, 1.55f, 0f);
            cameraObject.AddComponent<Camera>();
            cameraObject.AddComponent<AudioListener>();
            player.AddComponent<FirstPersonController>().SendMessage("Awake", SendMessageOptions.DontRequireReceiver);

            GameObject lightObject = new GameObject("Desert Sun");
            Light sun = lightObject.AddComponent<Light>();
            sun.type = LightType.Directional;
            sun.intensity = 1.25f;
            lightObject.transform.rotation = Quaternion.Euler(42f, -28f, 0f);

            GameObject systems = new GameObject("Campaign Systems");
            systems.AddComponent<Campaign.CampaignManager>();
            systems.AddComponent<Weather.StormDirector>();

            string path = "Assets/TorNado/Scenes/ArizonaPrototype.unity";
            System.IO.Directory.CreateDirectory("Assets/TorNado/Scenes");
            EditorSceneManager.SaveScene(scene, path);
            EditorBuildSettings.scenes = new[] { new EditorBuildSettingsScene(path, true) };
            Selection.activeGameObject = player;
            Debug.Log("TorNado prototype scene created. Press Play to test first-person movement.");
        }

        private static Material Material(Color color)
        {
            Shader shader = Shader.Find("Universal Render Pipeline/Lit") ?? Shader.Find("Standard");
            Material material = new Material(shader);
            material.color = color;
            return material;
        }
    }
}
#endif
