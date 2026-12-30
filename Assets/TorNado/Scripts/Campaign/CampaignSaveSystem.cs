using System.IO;
using UnityEngine;

namespace TorNado.Campaign
{
    public static class CampaignSaveSystem
    {
        private const string SaveFile = "tornado-campaign.json";
        private static string PathName => Path.Combine(Application.persistentDataPath, SaveFile);

        public static void Save(CampaignState state)
        {
            if (state == null) return;
            string json = JsonUtility.ToJson(state, true);
            string temporary = PathName + ".tmp";
            File.WriteAllText(temporary, json);
            if (File.Exists(PathName)) File.Delete(PathName);
            File.Move(temporary, PathName);
        }

        public static CampaignState Load()
        {
            if (!File.Exists(PathName)) return new CampaignState();
            try { return JsonUtility.FromJson<CampaignState>(File.ReadAllText(PathName)) ?? new CampaignState(); }
            catch (System.Exception exception)
            {
                Debug.LogError($"TorNado save could not be read: {exception.Message}");
                return new CampaignState();
            }
        }
    }
}
