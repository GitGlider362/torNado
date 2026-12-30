using System.Collections.Generic;
using UnityEngine;

namespace TorNado.Weather
{
    public struct TriangulationResult
    {
        public bool IsValid;
        public Vector2 Position;
        public float MeanResidual;
        public int UsedObservations;
        public string Message;
    }

    public static class AzimuthTriangulator
    {
        // Least-squares intersection of bearing lines. A report is a ray from a known
        // observer position in the measured azimuth direction.
        public static TriangulationResult Solve(IReadOnlyList<ObservationReport> reports, float maxResidual = 8f)
        {
            if (reports == null || reports.Count < 2)
                return Invalid("Нужно минимум два наблюдателя.");

            float a = 0f, b = 0f, c = 0f, d = 0f, e = 0f;
            int used = 0;
            foreach (var report in reports)
            {
                Vector2 dir = report.Direction;
                if (dir.sqrMagnitude < 0.99f) continue;
                Vector2 normal = new Vector2(-dir.y, dir.x);
                float weight = 1f / Mathf.Max(0.25f, report.uncertaintyDegrees * report.uncertaintyDegrees + report.ageSeconds * 0.02f);
                float nx = normal.x, ny = normal.y;
                float rhs = Vector2.Dot(normal, report.observerPosition);
                a += weight * nx * nx;
                b += weight * nx * ny;
                c += weight * ny * ny;
                d += weight * nx * rhs;
                e += weight * ny * rhs;
                used++;
            }

            float determinant = a * c - b * b;
            if (used < 2 || Mathf.Abs(determinant) < 0.0001f)
                return Invalid("Азимуты почти параллельны: точку определить нельзя.");

            Vector2 point = new Vector2((d * c - b * e) / determinant, (a * e - b * d) / determinant);
            float residual = 0f;
            foreach (var report in reports)
            {
                Vector2 delta = point - report.observerPosition;
                Vector2 normal = new Vector2(-report.Direction.y, report.Direction.x);
                residual += Mathf.Abs(Vector2.Dot(delta, normal));
            }
            residual /= reports.Count;
            return new TriangulationResult
            {
                IsValid = residual <= maxResidual,
                Position = point,
                MeanResidual = residual,
                UsedObservations = used,
                Message = residual <= maxResidual ? "Положение шторма рассчитано." : "Наблюдения расходятся: запросите повторные азимуты."
            };
        }

        private static TriangulationResult Invalid(string message) =>
            new TriangulationResult { IsValid = false, Message = message };
    }
}
