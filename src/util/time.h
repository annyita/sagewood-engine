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
		static timer workerTimer;

		static void updateTimer(timer& t);

	private:
	};
}