using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Collections.Generic;

public class Entity : InternalObject {

    public Entity(ulong handle) : base(handle)
    {
    }

    public void SetActive(bool active) {
        i_SetActive(handle, active);
    }

    bool IsActive() {
        return i_IsActive(handle);
    }

    public void SetName(string name) {
        i_SetName(handle, name);
    }

    public string GetName() {
        return i_GetName(handle);
    }

    public Entity GetParent() {
        return new Entity(i_GetParent(handle));
    }

    public void AddChild(Entity entity) {
        i_AddChild(handle, entity.handle);
    }

    public Entity[] GetChildren() 
    {
        return i_GetChildren(handle);
    }    

    public AABB GetAABB() {
        return i_GetAABB(handle);
    }

    public Scene GetScene() {
        return new Scene(i_GetScene(handle));
    }

    public Vec3 GetPosition() {
        return i_GetPosition(handle);
    }

    public void SetPosition(Vec3 position) {
        i_SetPosition(handle, position);
    }

    public Vec3 GetScale() {
        return i_GetScale(handle);
    }

    public void SetScale(Vec3 scale) {
        i_SetScale(handle, scale);
    }

    public Quat GetRotation() {
        return i_GetRotation(handle);
    }

    public void SetRotation(Quat rotation) {
        i_SetRotation(handle, rotation);
    }

    public Entity Duplicate() {
        return new Entity(i_Duplicate(handle));
    }

    public void AddComponent<T>() where T : EntityComponent
    {
        int componentType = EntityComponent.GetComponentID<T>();
        i_AddComponent(handle, componentType);
    }

    public void RemoveComponent<T>() where T : EntityComponent
    {
        int componentType = EntityComponent.GetComponentID<T>();
        i_RemoveComponent(handle, componentType);
    }

    public T GetComponent<T>() where T : EntityComponent, new() 
    {
        int componentType = EntityComponent.GetComponentID<T>();
        ulong ptr = i_GetComponent(handle, componentType);
        if (ptr == 0)
            return default(T);

        T result = new T();
        result.SetHandle(ptr);
        return result;
    }

    public T GetScript<T>() where T : EntityScript
    {
        return (T)((object)i_GetScript(handle, typeof(T).Name));
    }

    public T AddScript<T>() where T : EntityScript
    {
        return (T)((object)i_AddScript(handle, typeof(T).Name));
    }

    //INTERNALS

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_GetParent(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_AddChild(ulong handle, ulong child_handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Entity[] i_GetChildren(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_GetScene(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern AABB i_GetAABB(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetActive(ulong handle, bool active);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern bool i_IsActive(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern string i_GetName(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetName(ulong handle, string name);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Vec3 i_GetPosition(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetPosition(ulong handle, Vec3 position);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Vec3 i_GetScale(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Vec3 i_SetScale(ulong handle, Vec3 scale);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Quat i_GetRotation(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetRotation(ulong handle, Quat rotation);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_Duplicate(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_RemoveComponent(ulong handle, int type);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_GetComponent(ulong handle, int type);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_AddComponent(ulong handle, int type);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern EntityScript i_GetScript(ulong handle, string type);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern EntityScript i_AddScript(ulong handle, string type);
}