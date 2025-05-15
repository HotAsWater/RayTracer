#include "Matrices.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace Math
{
	Math::Vec3 MatrciesMethods::rotateVector(const Math::Vec3 &v, const Math::Vec3 &rotation)
	{
	    double pitch = rotation.getX();
	    double yaw   = rotation.getY();
	    double roll  = rotation.getZ();

	    // Rotation around X (pitch) 	--- makes it go up/down
	    double sinX = sin(pitch);
	    double cosX = cos(pitch);

	    // Rotation around Y (yaw)		--- makes it go left/right
	    double sinY = sin(yaw);
	    double cosY = cos(yaw);

	    // Rotation around Z (roll)		--- makes it go back/forward
	    double sinZ = sin(roll);
	    double cosZ = cos(roll);

	    double m[3][3];

	    m[0][0] = cosY * cosZ;
	    m[0][1] = cosY * sinZ;
	    m[0][2] = -sinY;

	    m[1][0] = sinX * sinY * cosZ - cosX * sinZ;
	    m[1][1] = sinX * sinY * sinZ + cosX * cosZ;
	    m[1][2] = sinX * cosY;

	    m[2][0] = cosX * sinY * cosZ + sinX * sinZ;
	    m[2][1] = cosX * sinY * sinZ - sinX * cosZ;
	    m[2][2] = cosX * cosY;

	    return Math::Vec3(
	        m[0][0] * v.getX() + m[0][1] * v.getY() + m[0][2] * v.getZ(),
	        m[1][0] * v.getX() + m[1][1] * v.getY() + m[1][2] * v.getZ(),
	        m[2][0] * v.getX() + m[2][1] * v.getY() + m[2][2] * v.getZ()
	    );
	}

	Math::Point3D MatrciesMethods::rotateVector(const Math::Point3D &v, const Math::Vec3 &rotation)
	{
	    double pitch = rotation.getX();
	    double yaw   = rotation.getY();
	    double roll  = rotation.getZ();

	    // Rotation around X (pitch) 	--- makes it go up/down
	    double sinX = sin(pitch);
	    double cosX = cos(pitch);

	    // Rotation around Y (yaw)		--- makes it go left/right
	    double sinY = sin(yaw);
	    double cosY = cos(yaw);

	    // Rotation around Z (roll)		--- makes it go back/forward
	    double sinZ = sin(roll);
	    double cosZ = cos(roll);

	    double m[3][3];

	    m[0][0] = cosY * cosZ;
	    m[0][1] = cosY * sinZ;
	    m[0][2] = -sinY;

	    m[1][0] = sinX * sinY * cosZ - cosX * sinZ;
	    m[1][1] = sinX * sinY * sinZ + cosX * cosZ;
	    m[1][2] = sinX * cosY;

	    m[2][0] = cosX * sinY * cosZ + sinX * sinZ;
	    m[2][1] = cosX * sinY * sinZ - sinX * cosZ;
	    m[2][2] = cosX * cosY;

	    return Math::Point3D (
	        m[0][0] * v.getX() + m[0][1] * v.getY() + m[0][2] * v.getZ(),
	        m[1][0] * v.getX() + m[1][1] * v.getY() + m[1][2] * v.getZ(),
	        m[2][0] * v.getX() + m[2][1] * v.getY() + m[2][2] * v.getZ()
	    );
	}
}
