// Copyright (c) Microsoft Corporation.
// Licensed under the MIT license.

#pragma once

#include <winrt/Windows.UI.Composition.h>

#include "BlurredAcrylicBrush.g.h"

namespace winrt::Microsoft::Terminal::Control::implementation
{
    struct BlurredAcrylicBrush : BlurredAcrylicBrushT<BlurredAcrylicBrush>
    {
        // The blur the stock AcrylicBrush uses.
        static constexpr float DefaultBlurAmount = 30.0f;

        BlurredAcrylicBrush() = default;

        float BlurAmount() const noexcept { return _blurAmount; }
        void BlurAmount(float value);

        winrt::Windows::UI::Color TintColor() const noexcept { return _tintColor; }
        void TintColor(const winrt::Windows::UI::Color& value);

        double TintOpacity() const noexcept { return _tintOpacity; }
        void TintOpacity(double value);

        // IXamlCompositionBrushBaseOverrides
        void OnConnected();
        void OnDisconnected();

    private:
        void _rebuild();
        void _updateTint();
        winrt::Windows::UI::Color _effectiveTint() const;

        float _blurAmount{ DefaultBlurAmount };
        bool _connected{ false };
        winrt::Windows::UI::Color _tintColor{};
        double _tintOpacity{ 1.0 };
        winrt::Windows::UI::Composition::CompositionEffectBrush _effectBrush{ nullptr };
    };
}

namespace winrt::Microsoft::Terminal::Control::factory_implementation
{
    BASIC_FACTORY(BlurredAcrylicBrush);
}
