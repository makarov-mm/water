#pragma once

#include <glad/gl.h>

#include <memory>

class Texture2D;
class ComputeShader;

// A height field water simulation based on the 2D wave equation with damping.
// The water rests perfectly still until disturbed. Drops injected by the mouse
// create rings that propagate, reflect off the borders, interfere and fade.
//
// State lives in a ping pong pair of RG32F textures: x is the current height
// and y is the previous height, which is all the leapfrog integration needs.
class WaveSimulation
{
public:
    WaveSimulation(int width, int height);
    ~WaveSimulation();

    WaveSimulation(const WaveSimulation&) = delete;
    WaveSimulation& operator=(const WaveSimulation&) = delete;

    // Advances the simulation. Internally runs a few fixed size substeps so
    // the integration stays stable regardless of the frame rate.
    void step(float dt);

    // Injects a Gaussian displacement at a normalized position (0..1).
    // Negative amounts push the surface down, which reads as a finger dip.
    void addDrop(float nx, float ny, float radiusCells, float amount);

    int width() const { return m_width; }

    // The renderer reads the current height from the .r channel.
    const Texture2D& heightTexture() const { return *m_field[m_cur]; }

private:
    int m_width = 0;
    int m_height = 0;
    int m_cur = 0;

    std::unique_ptr<Texture2D> m_field[2];
    std::unique_ptr<ComputeShader> m_waveShader;
    std::unique_ptr<ComputeShader> m_splatShader;

    // c^2 * dt^2 / dx^2 per substep. The stability limit in 2D is 0.5.
    static constexpr float kWaveCoeff = 0.32f;
    static constexpr float kDamping = 0.9965f;
};
