signed char scale_controller_axis_deadzone(signed char axis, int deadzone)
{
    int magnitude = axis >= 0 ? axis : -axis;
    signed char narrowed = (signed char)magnitude;
    signed char scaled;
    narrowed = (signed char)(narrowed - deadzone);
    if (narrowed < 0) {
        narrowed = 0;
    }
    scaled = (signed char)(int)(narrowed * (128.0f / (128.0f - (float)deadzone)));
    return (signed char)(axis >= 0 ? scaled : -scaled);
}

