#pragma once

namespace sage {

	class Time {
	public:

		struct timer {
			float deltatime;
			float lastFrameTime;
			float time;
			float priorTime;
			int frame;
		};

		static timer mainTimer;

		static void updateTimer(timer& t);

	private:
	};
}