#ifndef CAT_TIMER_H
#define CAT_TIMER_H

#include <cassert>
#include <chrono>
#include <concepts>
#include <algorithm>

namespace cat
{
	constexpr float _micro_to_seconds = 1000000.f;

	template<std::floating_point T = float>
	class stopwatch
	{
	public:
		explicit stopwatch() = default;

		/*
		Resets stopwatch and stops timing
		*/
		void reset()
		{
			m_start = std::chrono::high_resolution_clock::now();
			m_elapsed_time = 0.f;
			m_running = false;
		}
		/*
		Resets stopwatch and starts timing
		*/
		void start()
		{
			m_start = std::chrono::high_resolution_clock::now();
			m_running = true;
		}
		/*
		Stops timing
		*/
		void stop()
		{
			m_elapsed_time = elapsed();
			m_running = false;
		}
		/*
		Resumes timing
		*/
		void resume()
		{
			m_running = true;
		}
		
		bool running() const
		{
			return m_running;
		}
		/*
		Returns the elapsed time in seconds
		*/
		T elapsed() const
		{
			if (m_running)
			{
				return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - m_start).count() / _micro_to_seconds;
			}

			return m_elapsed_time;
		}

	protected:
		std::chrono::time_point<std::chrono::high_resolution_clock> m_start{ std::chrono::high_resolution_clock::now() };
		T m_elapsed_time{ 0.f };
		bool m_running{ false };
	};
	template<std::floating_point T = float>
	class timer final : public stopwatch<T>
	{
	public:
		explicit timer(T seconds_duration)
			: stopwatch<T>()
			, m_duration{ seconds_duration }
		{ }

		/*
		Sets the duration
		*/
		void set(T seconds_duration)
		{
			m_duration = seconds_duration;
		}
		
		/*
		Returns the remaining time in seconds
		*/
		T remaining() const
		{
			return std::max<T>(m_duration - stopwatch<T>::elapsed(), 0.);
		}
		T duration() const
		{
			return m_duration;
		}
		bool done() const
		{
			return stopwatch<T>::elapsed() >= m_duration;
		}
		int times_done() const
		{
			return static_cast<int>(stopwatch<T>::elapsed() / m_duration);
		}

	private:
		T m_duration;
	};

	template<std::floating_point T = float>
	class mstopwatch
	{
	public:
		explicit mstopwatch() = default;

		/*
		Increments elapsed time by delta_time
		*/
		void update(T delta_time)
		{
			if (m_running)
			{
				m_elapsed_time += delta_time;
			}
		}
		/*
		Resets stopwatch and stops timing
		*/
		void reset()
		{
			m_elapsed_time = 0.f;
			m_running = false;
		}
		/*
		Resets stopwatch and starts timing
		*/
		void start()
		{
			m_elapsed_time = 0.f;
			m_running = true;
		}
		/*
		Stops timing
		*/
		void stop()
		{
			m_running = false;
		}
		/*
		Resumes timing
		*/
		void resume()
		{
			m_running = true;
		}

		bool running() const
		{
			return m_running;
		}

		T elapsed() const
		{
			return m_elapsed_time;
		}

	protected:
		T m_elapsed_time{ 0.f };
		bool m_running{ false };
	};
	template<std::floating_point T = float>
	class mtimer final : public mstopwatch<T>
	{
	public:
		explicit mtimer(T duration)
			: mstopwatch<T>()
			, m_duration{ duration }
		{ }

		/*
		Sets duration
		*/
		void set(T duration)
		{
			m_duration = duration;
		}
		
		/*
		Returns the number of times duration has elapsed and applies modulo to elapsed time using duration
		*/
		int modulo_get()
		{
			assert(m_duration != 0.f && "timer::modulo_get() is invalid for duration 0");

			int amount{ times_done() };
			mstopwatch<T>::m_elapsed_time -= m_duration * amount;
			return amount;
		}
		/*
		If done, returns true and decrements elapsed time by duration. Otherwise returns false.
		*/
		bool decrement_get()
		{
			if (done())
			{
				mstopwatch<T>::m_elapsed_time -= m_duration;
				return true;
			}

			return false;
		}

		T remaining() const
		{
			return std::max<T>(m_duration - mstopwatch<T>::m_elapsed_time, 0.);
		}
		T duration() const
		{
			return m_duration;
		}
		bool done() const
		{
			return mstopwatch<T>::m_elapsed_time >= m_duration;
		}
		int times_done() const
		{
			return static_cast<int>(mstopwatch<T>::m_elapsed_time / m_duration);
		}

	private:
		T m_duration;
	};
}

#endif
