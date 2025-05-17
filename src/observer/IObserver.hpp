#pragma once

namespace RayTracer
{
	template <typename T>
	class IObserver {
	public:
		virtual ~IObserver() = default;
		virtual void onNotify(const T& data) = 0;
	};
}
