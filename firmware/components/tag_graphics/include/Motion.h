#pragma once

#include <initializer_list>

/** Holds each value in turn and moves quickly between them, like a glance. */
float glance(float time, float holdSeconds, std::initializer_list<float> values);
