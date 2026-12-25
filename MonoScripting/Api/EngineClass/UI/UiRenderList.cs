using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

public class UiRenderList
{
    public static void DrawSprite(Rect bounds, float rotation, Resource sprite, Vec2 uvMin, Vec2 uvMax)
    {
        i_DrawSprite(bounds, rotation, sprite.GetHandle(), uvMin, uvMax);
    }

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_DrawSprite(Rect bounds, float rotation, ulong sprite, Vec2 uv_min, Vec2 uv_max);

    [MethodImpl(MethodImplOptions.InternalCall)]
    public static extern void DrawText(Rect bounds, float rotation, string text, string font, Color color);
}