using UnityEngine;

namespace TorNado.Campaign
{
    public sealed class CampaignManager : MonoBehaviour
    {
        public CampaignState State { get; private set; }

        private void Awake()
        {
            State = CampaignSaveSystem.Load();
        }

        public void EndShiftAndSleep()
        {
            State.AdvanceDay();
            CampaignSaveSystem.Save(State);
        }

        public void AddReward(int money, int research)
        {
            State.money = Mathf.Max(0, State.money + money);
            State.researchPoints = Mathf.Max(0, State.researchPoints + research);
            CampaignSaveSystem.Save(State);
        }
    }
}
