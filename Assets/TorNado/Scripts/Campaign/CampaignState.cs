using System;
using UnityEngine;

namespace TorNado.Campaign
{
    [Serializable]
    public sealed class CampaignState
    {
        public int day = 1;
        public int money = 180;
        public int researchPoints;
        public int wallReinforcement;
        public int equipmentLevel = 1;
        public float stationIntegrity = 100f;
        public float food = 75f;
        public bool finalStormSurvived;

        public void AdvanceDay()
        {
            day = Mathf.Clamp(day + 1, 1, 73);
            food = Mathf.Max(0f, food - 12f);
        }
    }
}
