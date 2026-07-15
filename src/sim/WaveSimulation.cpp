#include "sim/WaveSimulation.hpp"

#include "gl/ComputeShader.hpp"
#include "gl/Texture2D.hpp"

#include <algorithm>

WaveSimulation::WaveSimulation(int width, int height)
    : m_width(width), m_height(height)
{
    for (auto& field : m_field)
    {
        field = std::make_unique<Texture2D>(width, height, GL_RG32F);
    }

    m_waveShader = std::make_unique<ComputeShader>("compute/wave.comp");
    m_splatShader = std::make_unique<ComputeShader>("compute/splat.comp");
}

WaveSimulation::~WaveSimulation() = default;

void WaveSimulation::step(float dt)
{
    // A few fixed substeps per frame. The wave coefficient is tuned per
    // substep, so more substeps means faster waves, not instability.
    const int substeps = std::clamp(static_cast<int>(dt * 180.0f), 1, 4);

    m_waveShader->use();
    m_waveShader->setInt("uField", 0);
    m_waveShader->setVec2("uTexel", 1.0f / m_width, 1.0f / m_height);
    m_waveShader->setVec2("uGrid", static_cast<float>(m_width), static_cast<float>(m_height));
    m_waveShader->setFloat("uWaveCoeff", kWaveCoeff);
    m_waveShader->setFloat("uDamping", kDamping);

    for (int i = 0; i < substeps; ++i)
    {
        const int next = 1 - m_cur;
        m_field[static_cast<size_t>(m_cur)]->bindUnit(0);
        m_field[static_cast<size_t>(next)]->bindImage(0, GL_WRITE_ONLY);
        m_waveShader->dispatch(m_width, m_height);
        m_cur = next;
    }
}

void WaveSimulation::addDrop(float nx, float ny, float radiusCells, float amount)
{
    // Adds to the current height only. Displacing the surface without touching
    // the previous height gives the drop an initial velocity, which is what
    // makes a ring expand from it.
    m_splatShader->use();
    m_field[static_cast<size_t>(m_cur)]->bindImage(0, GL_READ_WRITE);
    m_splatShader->setVec2("uPoint", nx, ny);
    m_splatShader->setVec2("uGrid", static_cast<float>(m_width), static_cast<float>(m_height));
    m_splatShader->setFloat("uRadius", radiusCells);
    m_splatShader->setVec4("uValue", amount, 0.0f, 0.0f, 0.0f);
    m_splatShader->dispatch(m_width, m_height);
}
