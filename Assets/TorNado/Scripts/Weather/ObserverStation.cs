using UnityEngine;

namespace TorNado.Weather
{
    public sealed class ObserverStation : MonoBehaviour
    {
        [SerializeField] private string observerId = "POST-01";
        [SerializeField] private Transform target;
        [SerializeField, Min(0f)] private float bearingError = 1.5f;
        [SerializeField, Min(0f)] private float reportAgeSeconds;

        public ObservationReport CreateReport()
        {
            Vector3 origin = transform.position;
            Vector3 destination = target != null ? target.position : origin + transform.forward * 100f;
            Vector3 flat = destination - origin;
            flat.y = 0f;
            float azimuth = Mathf.Repeat(Mathf.Atan2(flat.x, flat.z) * Mathf.Rad2Deg + Random.Range(-bearingError, bearingError), 360f);
            return new ObservationReport
            {
                observerId = observerId,
                observerPosition = new Vector2(origin.x, origin.z),
                azimuthDegrees = azimuth,
                uncertaintyDegrees = bearingError,
                ageSeconds = reportAgeSeconds
            };
        }
    }
}
