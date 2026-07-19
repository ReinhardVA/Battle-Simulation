#include "Window.h"
#include "Vector2.h"
#include <cstdint>

namespace Core
{
	Window::Window(const WindowSpecification& specification) : m_specification(specification) {
	}

	Window::~Window()
	{
		Destroy();
	}

	void Window::Create()
	{
		sf::VideoMode videoMode({ m_specification.Width, m_specification.Height });

		m_window = std::make_unique<sf::RenderWindow>(videoMode, m_specification.Title);

		m_window->setVerticalSyncEnabled(m_specification.VSync);
	}

	void Window::Destroy()
	{
		if (m_window && m_window->isOpen())
			m_window->close();
		m_window.reset();
	}

	void Window::Update()
	{
		if (m_window)
			m_window->display();
	}

	void Window::ProcessEvents()
	{
		while (const std::optional event = m_window->pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				m_window->close();
		}
	}

	Core::Vector2<uint32_t> Window::GetFrameBufferSize() const
	{
		if (m_window) {
			Core::Vector2<uint32_t> size = Core::Vector2<uint32_t>(m_window->getSize().x, m_window->getSize().y);
			return size;
		}
		return Core::Vector2<uint32_t>(0, 0);
	}

	bool Window::ShouldClose() const
	{
		return m_window ? !m_window->isOpen() : true;
	}
}