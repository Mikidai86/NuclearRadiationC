#include "RadiationZoneGeometry.h"

namespace RadiationGeometry
{
	FVector ToLocal(const FRadiationShape& Shape, const FVector& WorldPoint)
	{
		return Shape.WorldTransform.InverseTransformPosition(WorldPoint);
	}

	FVector ToWorld(const FRadiationShape& Shape, const FVector& LocalPoint)
	{
		return Shape.WorldTransform.TransformPosition(LocalPoint);
	}

	bool ContainsPoint(const FRadiationShape& Shape, const FVector& WorldPoint)
	{
		const FVector P = ToLocal(Shape, WorldPoint);
		switch (Shape.Type)
		{
		case ERadiationShapeType::OBB:
			return FMath::Abs(P.X) <= Shape.Extent.X + KINDA_SMALL_NUMBER
				&& FMath::Abs(P.Y) <= Shape.Extent.Y + KINDA_SMALL_NUMBER
				&& FMath::Abs(P.Z) <= Shape.Extent.Z + KINDA_SMALL_NUMBER;
		case ERadiationShapeType::Sphere:
			return P.SizeSquared() <= Shape.Extent.X * Shape.Extent.X + KINDA_SMALL_NUMBER;
		case ERadiationShapeType::Capsule:
		{
			const float H = Shape.Extent.Z;
			const float R = Shape.Extent.X;
			const float ClampedZ = FMath::Clamp(P.Z, -H, H);
			const float DXY = P.X * P.X + P.Y * P.Y;
			const float DZ = P.Z - ClampedZ;
			return DXY + DZ * DZ <= R * R + KINDA_SMALL_NUMBER;
		}
		default:
			return false;
		}
	}

	bool SegmentIntersect(const FRadiationShape& Shape, const FVector& Start, const FVector& End, FRadiationZoneContact& OutContact)
	{
		const FVector A = ToLocal(Shape, Start);
		const FVector B = ToLocal(Shape, End);
		const FVector D = B - A;

		switch (Shape.Type)
		{
		case ERadiationShapeType::OBB:
		{
			float Tmin = -TNumericLimits<float>::Max();
			float Tmax = TNumericLimits<float>::Max();
			int32 EntryAxis = 0;
			float EntrySign = 1.0f;
			for (int32 Axis = 0; Axis < 3; ++Axis)
			{
				const float H = Shape.Extent[Axis];
				if (FMath::Abs(D[Axis]) < KINDA_SMALL_NUMBER)
				{
					if (FMath::Abs(A[Axis]) > H) { return false; }
					continue;
				}
				const float InvD = 1.0f / D[Axis];
				float T1 = (-H - A[Axis]) * InvD;
				float T2 = (H - A[Axis]) * InvD;
				float Sign = 1.0f;
				if (T1 > T2) { Swap(T1, T2); Sign = -1.0f; }
				if (T1 > Tmin) { Tmin = T1; EntryAxis = Axis; EntrySign = Sign; }
				if (T2 < Tmax) { Tmax = T2; }
			}
			if (Tmin > Tmax || Tmax < 0.0f || Tmin > 1.0f) { return false; }
			const FVector EntryLocal = A + D * Tmin;
			const FVector ExitLocal = A + D * Tmax;
			FVector N(0.0f);
			N[EntryAxis] = -EntrySign;
			OutContact.EntryPoint = ToWorld(Shape, EntryLocal);
			OutContact.ExitPoint = ToWorld(Shape, ExitLocal);
			OutContact.EntryNormal = Shape.WorldTransform.TransformVectorNoScale(N).GetSafeNormal();
			OutContact.ChordLength = (ExitLocal - EntryLocal).Size();
			OutContact.bHasExit = true;
			return true;
		}
		case ERadiationShapeType::Sphere:
		{
			const float R = Shape.Extent.X;
			const float a = D.SizeSquared();
			if (a < KINDA_SMALL_NUMBER) { return false; }
			const float b = 2.0f * FVector::DotProduct(A, D);
			const float c = A.SizeSquared() - R * R;
			const float Disc = b * b - 4.0f * a * c;
			if (Disc < 0.0f) { return false; }
			const float SqrtDisc = FMath::Sqrt(Disc);
			const float T1 = (-b - SqrtDisc) / (2.0f * a);
			const float T2 = (-b + SqrtDisc) / (2.0f * a);
			if (T2 < 0.0f || T1 > 1.0f) { return false; }
			const FVector EntryLocal = A + D * FMath::Max(T1, 0.0f);
			const FVector ExitLocal = A + D * T2;
			OutContact.EntryPoint = ToWorld(Shape, EntryLocal);
			OutContact.ExitPoint = ToWorld(Shape, ExitLocal);
			OutContact.EntryNormal = Shape.WorldTransform.TransformVectorNoScale(EntryLocal.GetSafeNormal()).GetSafeNormal();
			OutContact.ChordLength = (ExitLocal - EntryLocal).Size();
			OutContact.bHasExit = true;
			return true;
		}
		case ERadiationShapeType::Capsule:
		{
			const float R = Shape.Extent.X;
			const float H = Shape.Extent.Z;
			float BestT = TNumericLimits<float>::Max();
			float WorstT = -TNumericLimits<float>::Max();
			bool bFound = false;

			auto TestSphere = [&](float CapZ)
			{
				const FVector C(0.0f, 0.0f, CapZ);
				const FVector Oc = A - C;
				const float a = D.SizeSquared();
				const float b = 2.0f * FVector::DotProduct(Oc, D);
				const float c = Oc.SizeSquared() - R * R;
				const float Disc = b * b - 4.0f * a * c;
				if (Disc < 0.0f) { return; }
				const float SqrtDisc = FMath::Sqrt(Disc);
				const float T1 = (-b - SqrtDisc) / (2.0f * a);
				const float T2 = (-b + SqrtDisc) / (2.0f * a);
				if (T2 < 0.0f || T1 > 1.0f) { return; }
				BestT = FMath::Min(BestT, T1);
				WorstT = FMath::Max(WorstT, T2);
				bFound = true;
			};
			TestSphere(H);
			TestSphere(-H);

			{
				const float a = D.X * D.X + D.Y * D.Y;
				if (a > KINDA_SMALL_NUMBER)
				{
					const float b = 2.0f * (A.X * D.X + A.Y * D.Y);
					const float c = A.X * A.X + A.Y * A.Y - R * R;
					const float Disc = b * b - 4.0f * a * c;
					if (Disc >= 0.0f)
					{
						const float SqrtDisc = FMath::Sqrt(Disc);
						const float T1 = (-b - SqrtDisc) / (2.0f * a);
						const float T2 = (-b + SqrtDisc) / (2.0f * a);
						for (const float T : { T1, T2 })
						{
							if (T < 0.0f || T > 1.0f) { continue; }
							const float Z = A.Z + D.Z * T;
							if (FMath::Abs(Z) <= H)
							{
								BestT = FMath::Min(BestT, T);
								WorstT = FMath::Max(WorstT, T);
								bFound = true;
							}
						}
					}
				}
			}
			if (!bFound || WorstT < 0.0f || BestT > 1.0f) { return false; }
			const FVector EntryLocal = A + D * FMath::Max(BestT, 0.0f);
			const FVector ExitLocal = A + D * WorstT;
			FVector AxisPoint(0.0f, 0.0f, FMath::Clamp(EntryLocal.Z, -H, H));
			FVector N = EntryLocal - AxisPoint;
			if (N.IsNearlyZero()) { N = FVector::UpVector; }
			OutContact.EntryPoint = ToWorld(Shape, EntryLocal);
			OutContact.ExitPoint = ToWorld(Shape, ExitLocal);
			OutContact.EntryNormal = Shape.WorldTransform.TransformVectorNoScale(N).GetSafeNormal();
			OutContact.ChordLength = (ExitLocal - EntryLocal).Size();
			OutContact.bHasExit = true;
			return true;
		}
		default:
			return false;
		}
	}

	FBox GetBounds(const FRadiationShape& Shape)
	{
		switch (Shape.Type)
		{
		case ERadiationShapeType::OBB:
		{
			const FTransform& T = Shape.WorldTransform;
			FBox Box(ForceInit);
			for (int32 i = 0; i < 8; ++i)
			{
				const FVector Corner(
					(i & 1) ? Shape.Extent.X : -Shape.Extent.X,
					(i & 2) ? Shape.Extent.Y : -Shape.Extent.Y,
					(i & 4) ? Shape.Extent.Z : -Shape.Extent.Z);
				Box += T.TransformPosition(Corner);
			}
			return Box;
		}
		case ERadiationShapeType::Sphere:
		{
			const FVector C = Shape.WorldTransform.GetLocation();
			const float R = Shape.Extent.X;
			return FBox(C - FVector(R), C + FVector(R));
		}
		case ERadiationShapeType::Capsule:
		{
			const FTransform& T = Shape.WorldTransform;
			const FVector A = T.TransformPosition(FVector(0.0f, 0.0f, Shape.Extent.Z));
			const FVector B = T.TransformPosition(FVector(0.0f, 0.0f, -Shape.Extent.Z));
			const float R = Shape.Extent.X;
			return FBox(FVector::Min(A, B) - FVector(R), FVector::Max(A, B) + FVector(R));
		}
		default:
			return FBox(ForceInit);
		}
	}
}
