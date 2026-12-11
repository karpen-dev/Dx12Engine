#include "Transform.hpp"

namespace DX12
{
    Transform::Transform()
        : m_position(0.0f, 0.0f, 0.0f)
          , m_rotation(0.0f, 0.0f, 0.0f)
          , m_scale(1.0f, 1.0f, 1.0f)
          , m_matrixDirty(true)
    {
        DirectX::XMStoreFloat4x4(&m_cachedMatrix, DirectX::XMMatrixIdentity());
    }

    void Transform::setPosition(float x, float y, float z)
    {
        m_position = DirectX::XMFLOAT3(x, y, z);
        m_matrixDirty = true;
    }

    void Transform::setRotation(float pith, float yaw, float roll)
    {
        m_rotation = DirectX::XMFLOAT3(pith, yaw, roll);
        m_matrixDirty = true;
    }

    void Transform::setScale(float x, float y, float z)
    {
        m_scale = DirectX::XMFLOAT3(x, y, z);
        m_matrixDirty = true;
    }

    void Transform::translate(float x, float y, float z)
    {
        m_position.x += x;
        m_position.y += y;
        m_position.z += z;

        m_matrixDirty = true;
    }

    void Transform::rotate(float pith, float yaw, float roll)
    {
        m_rotation.x += pith;
        m_rotation.y += yaw;
        m_rotation.z += roll;

        m_matrixDirty = true;
    }

    DirectX::XMFLOAT4X4 Transform::getMatrix() const {
        DirectX::XMMATRIX scaleMatrix = DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
        DirectX::XMMATRIX rotationMatrix = DirectX::XMMatrixRotationRollPitchYaw(
            DirectX::XMConvertToRadians(m_rotation.x),
            DirectX::XMConvertToRadians(m_rotation.y),
            DirectX::XMConvertToRadians(m_rotation.z)
        );
        DirectX::XMMATRIX translationMatrix = DirectX::XMMatrixTranslation(m_position.x, m_position.y, m_position.z);
        DirectX::XMMATRIX result = scaleMatrix * rotationMatrix * translationMatrix;

        if (m_parent) {
            DirectX::XMFLOAT4X4 parentMatrix = m_parent->getMatrix();
            result *= DirectX::XMLoadFloat4x4(&parentMatrix);
        }

        DirectX::XMFLOAT4X4 resultMatrix;
        DirectX::XMStoreFloat4x4(&resultMatrix, result);
        return resultMatrix;
    }

    const DirectX::XMFLOAT4X4& Transform::getWorldMatrix() {
        if (m_matrixDirty) {
            updateMatrix();
        }
        return m_worldMatrix;
    }

    void Transform::updateMatrix() {
        DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(
            DirectX::XMConvertToRadians(m_rotation.x),
            DirectX::XMConvertToRadians(m_rotation.y),
            DirectX::XMConvertToRadians(m_rotation.z)
        );

        DirectX::XMMATRIX translate = DirectX::XMMatrixTranslation(
            m_position.x,
            m_position.y,
            m_position.z
        );

        DirectX::XMMATRIX scale = DirectX::XMMatrixScaling(
            m_scale.x,
            m_scale.y,
            m_scale.z
        );

        DirectX::XMMATRIX world = scale * rotation * translate;
        if (m_parent) {
            DirectX::XMFLOAT4X4 parentMatrix = m_parent->getMatrix();
            world *= DirectX::XMLoadFloat4x4(&parentMatrix);
        }
        DirectX::XMStoreFloat4x4(&m_worldMatrix, world);
        m_matrixDirty = false;
    }
}
