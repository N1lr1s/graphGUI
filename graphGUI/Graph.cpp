#include "Graph.h"
#include "Renderer.h"

void Graph::Draw(Renderer& renderer, const RECT& plot)
{
	renderer.SetPen(RGB(255, 0, 0), 2);
	RECT worldRect;
	worldRect.left = renderer.m_coord.ScreenToWorld(plot.left, plot.top).x;
	worldRect.top = renderer.m_coord.ScreenToWorld(plot.left, plot.top).y;
	worldRect.right = renderer.m_coord.ScreenToWorld(plot.right, plot.bottom).x;
	worldRect.bottom = renderer.m_coord.ScreenToWorld(plot.right, plot.bottom).y;
	renderer.BeginClip(plot);
    for (double i = worldRect.left; i <= worldRect.right; i += 0.1) {
        double y1 = F(i);
		double y2 = F(i + 0.1);

		if (!((y1 >= worldRect.top || y1 <= worldRect.bottom) && (y2 >= worldRect.top || y2 <= worldRect.bottom))) {
			renderer.DrawLine(i, y1, i + 0.1, y2);
		}
    }
	renderer.SetPen(RGB(0, 0, 0), 1);
	renderer.EndClip();
}

double Graph::F(double x) const
{
    return m_function.Parabola(x);
}