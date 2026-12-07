#include "RadiationMath.h"

namespace RadiationMath
{
	void BorisStep(FVector& V, const FVector& B, float qOverM, float Dt)
	{
		const float Omega = B.Size() * FMath::Abs(qOverM);
		const float Angle = Omega * Dt;
		const int32 Sub = FMath::Clamp(FMath::CeilToInt(Angle / 0.05f), 1, 256);
		const float SubDt = Dt / Sub;

		for (int32 i = 0; i < Sub; ++i)
		{
			const FVector T = B * (qOverM * SubDt * 0.5f);
			const FVector VP = V + V.Cross(T);
			const FVector S = T * (2.0f / (1.0f + T.SizeSquared()));
			V = V + VP.Cross(S);
		}
	}

	void BorisPush(FVector& Pos, FVector& V, const FVector& B, float qOverM, float Dt)
	{
		const float Omega = B.Size() * FMath::Abs(qOverM);
		const float Angle = Omega * Dt;
		const int32 Sub = FMath::Clamp(FMath::CeilToInt(Angle / 0.01f), 1, 512);
		const float SubDt = Dt / Sub;

		for (int32 i = 0; i < Sub; ++i)
		{
			const FVector Vold = V;
			const FVector T = B * (qOverM * SubDt * 0.5f);
			const FVector VP = V + V.Cross(T);
			const FVector S = T * (2.0f / (1.0f + T.SizeSquared()));
			V = V + VP.Cross(S);
			Pos += (Vold + V) * (0.5f * SubDt);
		}
	}

	void Reflect(FVector& V, const FVector& N)
	{
		const FVector Norm = N.GetSafeNormal();
		V = V - 2.0f * FVector::DotProduct(V, Norm) * Norm;
	}

	void Moderate(FVector& V, float Drag, float Dt, float MinSpeed)
	{
		const float Speed = V.Size();
		if (Speed <= KINDA_SMALL_NUMBER)
		{
			return;
		}
		const float NewSpeed = FMath::Max(Speed * FMath::Exp(-FMath::Max(0.0f, Drag) * Dt), FMath::Max(MinSpeed, 0.0f));
		V *= NewSpeed / Speed;
	}
}
