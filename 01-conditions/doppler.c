#include <stdio.h>
#include <math.h>

#define H_KM        600.0
#define V_SAT_KM_S  7.56
#define F0_HZ       2.18e9
#define R_EARTH_KM  6371.0
#define C_KM_S      299792.458

int main(void)
{
    const double pi = 3.14159265358979323846;
    double alpha;

    printf("Enter elevation angle alpha (0..90 degrees): ");
    if (scanf("%lf", &alpha) != 1)
        return 1;
    if (alpha < 0.0 || alpha > 90.0) {
        printf("ERROR: angle must be between 0 and 90 degrees.\n");
        return 1;
    }

    double rad = alpha * pi / 180.0;
    double s = sin(rad);
    double c = cos(rad);

    /* 1. Дистанция до спутника, км. */
    double distance = sqrt(R_EARTH_KM * R_EARTH_KM * s * s +
                           2.0 * R_EARTH_KM * H_KM + H_KM * H_KM)
                      - R_EARTH_KM * s;

    /* 2. Радиальная скорость, м/с. */
    double vr = V_SAT_KM_S * (R_EARTH_KM * c) / (R_EARTH_KM * s + distance);
    double vr_ms = vr * 1000.0;

    /* 3. Дрейф времени, нс/с. */
    double drift = (vr_ms / (C_KM_S * 1000.0)) * 1e9;

    /* 4. Доплеровский сдвиг, кГц. */
    double beta = vr_ms / (C_KM_S * 1000.0);
    double fd = (F0_HZ * sqrt((1.0 + beta) / (1.0 - beta)) - F0_HZ) / 1000.0;

    printf("Distance: %.2f km\n", distance);
    printf("Radial velocity (vr): %.2f m/s\n", vr_ms);
    printf("Time drift (dT): %.4f ns/s\n", drift);
    printf("Doppler shift (fd): %.4f kHz\n", fd);

    if ((fd > 42.0 || drift > 18.0) && distance > 1000.0)
        printf("PROFILE: CRITICAL ERROR\n");
    else if (fd > 25.0 && drift > 10.0)
        printf("PROFILE: HIGH DYNAMIC MODE\n");
    else if (fd > 3.0 || fabs(drift) > 1.0)
        printf("PROFILE: NORMAL ACCELERATION\n");
    else
        printf("PROFILE: ZENITH MODE\n");

    return 0;
}
