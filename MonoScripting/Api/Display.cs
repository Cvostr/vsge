using System;
using System.Runtime.CompilerServices;

public class DisplayMode
{
    private int _width;
    private int _height;
    private double _refreshRate;

    public int Width => _width;
    public int Height => _height;
    public double RefreshRate => _refreshRate;

    public override string ToString()
    {
        return $"({_width} x {_height} @ {_refreshRate} Hz)";
    }
}

public class Display
{
    private ulong _id;
    private string _name;

    public ulong Id => _id;
    public string Name => _name;

    public static Display[] GetAll()
    {
        return i_GetAll();
    }

    public DisplayMode[] GetModes()
    {
        return i_GetModes(_id);
    }

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Display[] i_GetAll();

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern DisplayMode[] i_GetModes(ulong id);
}