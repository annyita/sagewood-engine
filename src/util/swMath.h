#pragma once

namespace sage {

	class swMath{
	public:

		// interpolation functions, first two are the same, just different names
		static float lerp(float a, float b, float f) {
			return a + f * (b - a);
		}

		static float mix(float a, float b, float f) {
			return a + f * (b - a);
		}
		// interpolation functions

	};
}