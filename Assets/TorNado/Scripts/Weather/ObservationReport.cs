using System;
using UnityEngine;

namespace TorNado.Weather
{
    [Serializable]
    public struct ObservationReport
    {
        public string observerId;
        public Vector2 observerPosition;
        [Range(0f, 360f)] public float azimuthDegrees;
        [Min(0f)] public float uncertaintyDegrees;
        public float ageSeconds;

        public Vector2 Direction
        {
            get
            {
                float radians = azimuthDegrees * Mathf.Deg2Rad;
                // Map convention: 0° = north (+Z), 90° = east (+X).
                return new Vector2(Mathf.Sin(radians), Mathf.Cos(radians)).normalized;
            }
        }
    }
}
