#include "Graph.h"
#include "Renderer.h"

void Graph::Draw(Renderer& renderer, const RECT& plot)
{
	renderer.SetPen(RGB(255, 0, 0), 2);
	double left = renderer.m_coord.ScreenToWorld(plot.left, plot.top).x;
	double right = renderer.m_coord.ScreenToWorld(plot.right, plot.bottom).x;
	double top = renderer.m_coord.ScreenToWorld(plot.left, plot.top).y;
	double bottom = renderer.m_coord.ScreenToWorld(plot.right, plot.bottom).y;
	double step = 0.01;

	renderer.BeginClip(plot);
    for (double i = left; i <= right; i += step) {
        double y1 = F(i);
		double y2 = F(i + step);

		if ((y1 <= top && y1 >= bottom) || (y2 <= top && y2 >= bottom)) {
			renderer.DrawLine(i, y1, i + step, y2);
		}
    }
	renderer.SetPen(RGB(0, 0, 0), 1);
	renderer.EndClip();
}

double Graph::F(double x) const
{
    return m_function.Parabola(x);
}