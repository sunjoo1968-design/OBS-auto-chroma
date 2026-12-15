#pragma once
#include "scene-transform.hpp"
#include <obs.h>
#include <QByteArray>

namespace ac {
SceneTransform sourceTransform(obs_source_t *source, QByteArray *lastScene = nullptr);
}
