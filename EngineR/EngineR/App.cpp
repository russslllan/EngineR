#include "App.h"
#include <sstream>
#include <iostream>
#include "Pyramid.h"
#include "Cone.h"
#include "Box.h"
#include "Melon.h"

App::App()
	:
	wnd(800, 600, "The Donkey Fart box")
{
	class Factory
	{
	public:
		Factory(Graphics& gfx)
			:
			gfx(gfx)
		{}

		std::unique_ptr<Drawable> operator()()
		{
			switch (typedist(rng))
			{
			case 0:
				return std::make_unique<Pyramid>(
					gfx, rng, adist, ddist,
					odist, rdist
				);
				break;

			case 1:
				return std::make_unique<Box>(
					gfx, rng, adist, ddist,
					odist, rdist
				);
				break;

			case 2:
				return std::make_unique<Melon>(
					gfx, rng, adist, ddist,
					odist, rdist, longdist, latdist
				);
				break;
				break;
			default:
				assert(false && "bad drawable type in factory");
				return{};
			}
		}

	private:
		Graphics& gfx;
		const float PI = 3.1415926535f;
		std::mt19937 rng{ std::random_device{}() };
		std::uniform_real_distribution<float> adist{ 0.0f, PI * 2.0f };
		std::uniform_real_distribution<float> ddist{ 0.0f, PI * 0.5f };
		std::uniform_real_distribution<float> odist{ 0.0f, PI * 0.08f };
		std::uniform_real_distribution<float> rdist{ 6.0f, 20.0f };

		std::uniform_real_distribution<float> bdist{ 0.4f, 3.0f };
		std::uniform_int_distribution<int> latdist{5, 20 };
		std::uniform_int_distribution<int> longdist{ 10, 40 };
		std::uniform_int_distribution<int> typedist{0, 2 };

	};

	Factory f(wnd.Gfx());
	pDrawables.reserve(nDrawables);
	std::generate_n(std::back_inserter(pDrawables), nDrawables, f);

	wnd.Gfx().SetProjection(DirectX::XMMatrixPerspectiveLH(1.0f, 3.0f/4.0f, 0.5f, 100.0f));
}

int App::Go()
{
	while(wnd.ProcessMessages())
	{
		DoFrame();
	}
	return 0;
}

App::~App()
{
}

void App::DoFrame()
{
	auto dt = timer.Mark();
	wnd.Gfx().ClearBuffer(0.07f, 0.0f, 0.12f);
	for (auto& b : pDrawables)
	{
		b->Update(dt);
		b->Draw(wnd.Gfx());
	}
	wnd.Gfx().EndFrame();
}
