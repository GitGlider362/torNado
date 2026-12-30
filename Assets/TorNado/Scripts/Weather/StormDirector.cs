using UnityEngine;

namespace TorNado.Weather
{
    public sealed class StormDirector : MonoBehaviour
    {
        [SerializeField] private Transform stormVisual;
        [SerializeField] private Vector3 startPosition = new Vector3(80f, 0f, 120f);
        [SerializeField] private Vector3 targetPosition = new Vector3(0f, 0f, 0f);
        [SerializeField, Min(0.1f)] private float travelSeconds = 180f;
        [SerializeField] private bool simulateOnStart = true;
        private float elapsed;

        public Vector3 CurrentPosition => Vector3.Lerp(startPosition, targetPosition, Mathf.Clamp01(elapsed / travelSeconds));
        public float Progress => Mathf.Clamp01(elapsed / travelSeconds);

        private void Start()
        {
            if (stormVisual != null) stormVisual.position = startPosition;
        }

        private void Update()
        {
            if (!simulateOnStart || Progress >= 1f) return;
            elapsed += Time.deltaTime;
            if (stormVisual != null) stormVisual.position = CurrentPosition;
        }

        public void SetStormPath(Vector3 from, Vector3 to, float duration)
        {
            startPosition = from;
            targetPosition = to;
            travelSeconds = Mathf.Max(0.1f, duration);
            elapsed = 0f;
            if (stormVisual != null) stormVisual.position = from;
        }
    }
}
