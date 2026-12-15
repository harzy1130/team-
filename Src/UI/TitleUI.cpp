#include "Pch.h"
#include "TitleUI.h"
#include "Application/main.h"
#include "SE/SE.h"
#include <cmath>
#include <algorithm>

namespace
{
    constexpr bool EnableTitleMist = false;
    constexpr float OrbitHalfWidth = 760.0f;
    constexpr float ConstellationScale = 2.4f;
    constexpr int MaxVisibleSigns = 5;
    constexpr float CrossingSeconds = 5.0f / 0.15f;
    float OrbitSpan(int count)
    {
        return std::max(1.0f, static_cast<float>(count) / MaxVisibleSigns);
    }
    static const Math::Rectangle MenuWords[] = {
        {209,143,840,160}, {286,538,680,160}, {70,930,1120,160}
    };
    constexpr float UnderlineSeconds = 0.22f;
    constexpr float ButtonY = -322.0f;
    constexpr float ButtonX[] = {-330.0f, 0.0f, 330.0f};
    const char* Labels[] = {"START", "LOAD", "SETTING"};
    bool InBox(const Math::Vector2& p, float x, float y, float halfX, float halfY)
    { return std::abs(p.x-x) <= halfX && std::abs(p.y-y) <= halfY; }
    float Clip(float t) { return std::max(0.0f,std::min(t,1.0f)); }
    float Fade(float t) { t=Clip(t);return t*t*(3.0f-2.0f*t); }
}

void TitleUI::Init(GameProgress* progress)
{
    Release();m_progress=progress ? progress : &GameProgress::GetInstance();
    m_settingLabels.Load("Src/UI/Texture/TitleUI/SettingLabels.png", false, false, true);
    m_menuLabels.Load("Src/UI/Texture/TitleUI/MenuLabels.png", false, false, true);
    m_background.Load("Src/UI/Texture/TitleUI/TitleBackground.png");
    m_capricornSpirit.Load("Src/UI/Texture/TitleUI/CapricornSpirit.png", false, false, true);
    m_capricornConstellation.Load("Src/UI/Texture/TitleUI/CapricornConstellation.png", false, false, true);
    if (EnableTitleMist) m_starMist.Load("Src/UI/Texture/TitleUI/DormantNebula.png", false, false, true);
    m_starGlow.Load("Src/UI/Texture/TitleUI/DormantStar.png", false, false, true);
    m_linearSampler.Attach(KdCreateSamplerState(D3D.GetDev(), SamplerFilterMode::Linear, 1,
        SamplerAddressingMode::Clamp, false));
    // 中央の一列だけを白くし、線形補間で細線の縁をなめらかにする。
    const UINT pixels[] = {0x00ffffff, 0xffffffff, 0x00ffffff};
    const D3D11_SUBRESOURCE_DATA strip = {pixels, sizeof(UINT), 0};
    m_softLine.Create(1, 3, DXGI_FORMAT_R8G8B8A8_UNORM, 1, &strip);
    m_last=Clock::now();ApplyVolumes();
}

void TitleUI::Release()
{
    if (m_settingsOpen) APP.m_window.SetEscapeCloseEnabled(true);
    m_linearSampler.Reset();
    m_softLine.Release();
    m_mistTime = 0.0f;
    m_starMist.Release();
    m_starGlow.Release();
    m_capricornSpirit.Release();
    m_spiritTime = 0.0f;
    m_capricornConstellation.Release();
    m_settingLabels.Release();
    m_menuLabels.Release();
    m_backHovered=false; m_underlineTime=0.0f;
    m_background.Release();m_progress=nullptr;m_visible=false;m_focused=false;
    m_previous=Input{};m_action=Action::None;m_settingsOpen=false;
    m_selected=0;m_hovered=-1;m_pressed=-1;m_settingRow=0;m_phase=0;
    m_message.clear();m_messageTime=0;
}

TitleUI::Input TitleUI::ReadInput() const
{
    Input input;
    const HWND window=GetActiveWindow();
    if (window==nullptr || GetForegroundWindow()!=window) return input;
    RECT client{};POINT mouse{};
    if (!GetClientRect(window,&client) || client.right<=0 || client.bottom<=0) return input;
    input.focused=true;
    if (GetCursorPos(&mouse) && ScreenToClient(window,&mouse))
    {
        input.mouseInside=mouse.x>=0 && mouse.x<client.right && mouse.y>=0 && mouse.y<client.bottom;
        input.mouse={mouse.x*SCREEN_WIDTH/client.right-RIGHT_EDGE,TOP_EDGE-mouse.y*SCREEN_HEIGHT/client.bottom};
    }
    const auto down=[](int key){return (GetAsyncKeyState(key)&0x8000)!=0;};
    input.mouseDown=down(VK_LBUTTON);input.confirm=down(VK_RETURN);input.resetStars=down(VK_F8);
    input.left=down(VK_LEFT)||down('A');input.right=down(VK_RIGHT)||down('D');
    input.up=down(VK_UP)||down('W');input.down=down(VK_DOWN)||down('S');return input;
}

void TitleUI::Update(bool visible)
{
    const auto now=Clock::now();const float seconds=std::chrono::duration<float>(now-m_last).count();m_last=now;
    Update(visible,ReadInput(),seconds);
    APP.m_window.SetEscapeCloseEnabled(!m_settingsOpen);
}

bool TitleUI::Enabled(int button) const
{ return button>=0 && button<3 && (button!=1 || (m_progress && m_progress->CanContinue())); }

void TitleUI::Update(bool visible,const Input& input,float seconds)
{
    if (!visible)
    {
        if(m_settingsOpen)CommitSettings();m_visible=false;m_focused=false;m_settingsOpen=false;
        m_backHovered=false; m_underlineTime=0.0f;
        m_action=Action::None;m_pressed=-1;m_previous=input;return;
    }
    if (!m_visible) m_phase = 0.0f;
    if(std::isfinite(seconds) && seconds>0)
    {
        const int count = static_cast<int>(GetConstellationCount());
        if (count == 0) m_phase = 0.0f;
        else if (m_visible)
        {
            // 初回の入場と周回を区別し、二周目以降は位相を [1, 2) に保つ。
            m_phase += std::min(seconds, 0.1f) / (CrossingSeconds * OrbitSpan(count));
            if (m_phase >= 2.0f) m_phase -= 1.0f;
        }
        m_spiritTime = std::fmod(m_spiritTime + std::min(seconds, 0.1f), 3.2f);
        if (EnableTitleMist) m_mistTime = std::fmod(m_mistTime + std::min(seconds, 0.1f), 60.0f);
        m_messageTime=std::max(0.0f,m_messageTime-seconds);
    }
    if(!input.focused && m_focused && m_settingsOpen)CommitSettings();
    if(!m_visible || !m_focused || !input.focused)
    {
        m_visible=true;m_focused=input.focused;m_previous=input;m_pressed=-1;m_hovered=-1;return;
    }
    const bool wasOpen = m_settingsOpen;
    const int oldButton = m_selected;
    const int oldRow = m_settingRow;
    const bool wasBack = m_backHovered;
    const bool click=input.mouseDown&&!m_previous.mouseDown;
    const bool release=!input.mouseDown&&m_previous.mouseDown;
    const bool confirm=input.confirm&&!m_previous.confirm;
    // F8 で星座の解放記録だけをリセットして保存する。
    if (!m_settingsOpen && input.resetStars && !m_previous.resetStars && m_progress)
    {
        if (m_progress->ResetConstellations()) m_phase = 0.0f;
        else ShowMessage("COULD NOT RESET CONSTELLATIONS");
    }
    const bool left=input.left&&!m_previous.left,right=input.right&&!m_previous.right;
    if(m_settingsOpen)
    {
        if((input.up&&!m_previous.up)||(input.down&&!m_previous.down))m_settingRow=1-m_settingRow;
        const bool moved = input.mouse.x != m_previous.mouse.x || input.mouse.y != m_previous.mouse.y;
        if (input.mouseInside && (click || (moved && !input.mouseDown)))
            for (int row=0; row<2; ++row)
                if (InBox(input.mouse,0,45.0f-row*78.0f,260,25)) m_settingRow=row;
        if (!input.mouseInside || left || right || input.up || input.down) m_backHovered=false;
        else if (moved || click) m_backHovered=InBox(input.mouse,0,-115,110,24);
        auto data=m_progress->GetData();float* volume=m_settingRow==0 ? &data.bgmVolume : &data.seVolume;
        bool changed=false;
        if(left||right){*volume=Clip(*volume+(right?0.05f:-0.05f));changed=true;}
        if(input.mouseDown && input.mouseInside && InBox(input.mouse,40.0f,45.0f-m_settingRow*78.0f,140,25))
        { *volume=Clip((input.mouse.x+90.0f)/260.0f);changed=true; }
        if(changed){m_progress->SetVolumes(data.bgmVolume,data.seVolume);ApplyVolumes();}
        if(release || left || right)CommitSettings();
        const bool closeClick=release && input.mouseInside && InBox(input.mouse,0,-115,110,24);
        if(confirm||closeClick){CommitSettings();m_settingsOpen=false;m_pressed=-1;}
    }
    else
    {
        m_hovered=-1;
        if(input.mouseInside)
            for(int i=0;i<3;++i)if(Enabled(i)&&InBox(input.mouse,ButtonX[i],ButtonY,128,25))m_hovered=i;
        const bool mouseMoved=std::abs(input.mouse.x-m_previous.mouse.x)>1 || std::abs(input.mouse.y-m_previous.mouse.y)>1;
        if(m_hovered>=0 && (mouseMoved || click))m_selected=m_hovered;
        if(left||right)
        { do {m_selected=(m_selected+(right?1:2))%3;}while(!Enabled(m_selected)); }
        if(click)m_pressed=m_hovered;
        if(release){if(m_pressed>=0&&m_pressed==m_hovered)Activate(m_pressed);m_pressed=-1;}
        if(confirm)Activate(m_selected);
    }
    if (!m_settingsOpen) m_backHovered=false;
    if (wasOpen != m_settingsOpen || oldButton != m_selected || oldRow != m_settingRow || wasBack != m_backHovered)
        m_underlineTime = 0.0f;
    else if (std::isfinite(seconds) && seconds>0)
        m_underlineTime = std::min(UnderlineSeconds, m_underlineTime+seconds);
    m_previous=input;
}

void TitleUI::DrawUnderline(int x, int y, int halfWidth) const
{
    // 選択が変わるたびに中央の一点から左右へ伸ばす。
    const float t = Fade(m_underlineTime / UnderlineSeconds);
    const int radius = 1 + static_cast<int>(std::lround((halfWidth-1)*t));
    const Math::Color gold(0.96f,0.89f,0.62f,1);
    SHADER.m_spriteShader.DrawBox(x,y,radius,1,&gold);
}

void TitleUI::Activate(int button)
{
    if(!Enabled(button))return;
    if(button==2){m_settingsOpen=true;m_settingRow=0;return;}
    m_action=button==0?Action::Start:Action::Load;
}

TitleUI::Action TitleUI::ConsumeAction(){const auto result=m_action;m_action=Action::None;return result;}
void TitleUI::ShowMessage(const std::string& message){m_message=message;m_messageTime=3.0f;}
void TitleUI::ApplyVolumes()
{ if(m_progress){SE.SetBgmVolume(m_progress->GetData().bgmVolume);SE.SetSeVolume(m_progress->GetData().seVolume);} }
void TitleUI::CommitSettings()
{ if(m_progress && !m_progress->Save())ShowMessage("SETTINGS COULD NOT BE SAVED"); }

std::size_t TitleUI::GetConstellationCount() const
{
    std::size_t count=0;if(m_progress)for(int i=0;i<12;++i)if(m_progress->IsUnlocked(i))++count;return count;
}

Math::Vector2 TitleUI::GetConstellationPosition(int zodiac) const
{
    if (!m_progress || !m_progress->IsUnlocked(zodiac)) return {0,0};
    const int count = static_cast<int>(GetConstellationCount());
    int rank = 0;
    for (int i = 0; i < zodiac; ++i)
        if (m_progress->IsUnlocked(i)) ++rank;

    // 先頭は画面右端から出発し、後続の星座は右の画面外で待機する。
    const float orbitLength = 2.0f * OrbitHalfWidth * OrbitSpan(count);
    const float entry = (OrbitHalfWidth - RIGHT_EDGE) / orbitLength;
    const float travel = m_phase + entry - static_cast<float>(rank) / count;
    // 負の移動量はそのまま残し、左端を通過した星座だけを右へ戻す。
    const float x = OrbitHalfWidth - orbitLength * std::fmod(travel, 1.0f);
    const float u = x / 640.0f;
    return {x, 210.0f - 135.0f * u * u + 18.0f * u};
}

void TitleUI::DrawMist(const Math::Vector2& center, int zodiac, float fade) const
{
    if (!m_starMist.GetSRView()) return;
    auto& sprite = SHADER.m_spriteShader;
    // 霧だけを別々の周期で流す。星図の軌道や角度には影響させない。
    const float t = DirectX::XM_2PI * m_mistTime / 60.0f;
    for (int i = 0; i < 3; ++i)
    {
        const float phase = t * (4 + i) + zodiac * 1.7f + i * DirectX::XM_2PI / 3.0f;
        const float x = center.x + (32.0f + i * 9.0f) * std::cos(phase);
        const float y = center.y + 29.0f * std::sin(phase);
        const float width = 213.0f + 24.0f * std::sin(phase + 1.2f);
        const float height = 91.0f + 19.0f * std::cos(phase);
        const float angle = 0.30f * std::sin(phase) - 0.30f + (i == 1 ? DirectX::XM_PI : 0.0f);
        const float opacity = (0.21f + 0.06f * std::cos(phase)) * fade;
        const Math::Color tint = i == 1 ? Math::Color(0.53f,0.85f,1,opacity)
                                        : Math::Color(0.78f,0.65f,1,opacity);
        sprite.SetMatrix(Math::Matrix::CreateScale(width, height, 1.0f)
            * Math::Matrix::CreateRotationZ(angle) * Math::Matrix::CreateTranslation(x,y,0));
        sprite.DrawTex(&m_starMist,0,0,1,1,nullptr,&tint);
    }
}

void TitleUI::DrawConstellations() const
{
    if(!m_progress)return;
    auto& sprite=SHADER.m_spriteShader;
    struct Figure
    {
        std::vector<Math::Vector2> stars;
        std::vector<std::pair<int,int>> lines;
    };
    // 牡羊・牡牛・双子・蟹・獅子・乙女・天秤・蠍・射手・山羊・水瓶・魚。
    // 小さな表示でも区別できるように簡略化した星図。
    static const Figure figures[12]={
        {{{-31,14},{-7,7},{14,-5},{27,-18}},{{0,1},{1,2},{2,3}}},
        {{{-32,25},{-16,6},{0,-12},{17,7},{32,25},{-28,-13}},{{0,1},{1,2},{2,3},{3,4},{1,5}}},
        {{{-24,26},{12,26},{-18,7},{18,5},{-23,-12},{22,-13},{-32,-26},{-8,-26},{9,-26},{32,-26}},{{0,1},{0,2},{1,3},{2,3},{2,4},{3,5},{4,6},{4,7},{5,8},{5,9}}},
        {{{-25,24},{0,6},{-5,-9},{-28,-24},{29,-20}},{{0,1},{1,2},{2,3},{2,4}}},
        {{{26,26},{10,27},{-3,15},{2,0},{18,-5},{30,4},{-9,-23},{-31,-23}},{{0,1},{1,2},{2,3},{3,4},{4,5},{5,0},{3,6},{6,7},{7,2}}},
        {{{-32,12},{-14,25},{2,9},{25,19},{12,-7},{32,-23},{-7,-26},{-26,-10}},{{0,1},{1,2},{2,3},{2,4},{4,5},{4,6},{6,7},{7,0}}},
        {{{0,27},{-29,3},{-18,-23},{22,-21},{30,5}},{{0,1},{1,2},{2,3},{3,4},{4,0},{1,4}}},
        {{{-33,25},{-20,17},{-5,12},{10,-4},{15,-23},{28,-27},{35,-13},{29,-2}},{{0,1},{1,2},{2,3},{3,4},{4,5},{5,6},{6,7}}},
        {{{-25,8},{-12,24},{8,17},{15,-3},{0,-22},{-23,-17},{-35,-5},{30,7},{35,-8}},{{0,1},{1,2},{2,3},{3,4},{4,5},{5,0},{0,6},{2,7},{7,8},{8,3},{0,3}}},
        {{{14,28},{18,16},{-4,-8},{-27,-18},{-32,-27},{-14,-23},{0,-25},{15,-19},{30,-17},{33,-7}},{{0,1},{1,2},{2,3},{3,4},{4,5},{5,6},{6,7},{7,8},{8,9},{9,1}}},
        {{{-31,17},{-15,25},{1,16},{17,24},{32,10},{11,-2},{-8,-11},{-26,-24},{14,-24}},{{0,1},{1,2},{2,3},{3,4},{2,5},{5,6},{6,7},{6,8}}},
        {{{-33,14},{-21,26},{-10,11},{-24,-1},{11,-18},{29,-8},{34,-23},{17,-28}},{{0,1},{1,2},{2,3},{3,0},{3,4},{4,5},{5,6},{6,7},{7,4}}}
    };
    if (GetConstellationCount() == 0) return;
    auto* context = D3D.GetDevContext();
    Microsoft::WRL::ComPtr<ID3D11SamplerState> previous;
    context->PSGetSamplers(0, 1, previous.GetAddressOf());
    if (m_linearSampler) context->PSSetSamplers(0, 1, m_linearSampler.GetAddressOf());

    for (int zodiac = 0; zodiac < 12; ++zodiac)
    {
        if (!m_progress->IsUnlocked(zodiac)) continue;
        const auto center = GetConstellationPosition(zodiac);
        if (std::abs(center.x) >= OrbitHalfWidth) continue;
        const float fade = Fade((OrbitHalfWidth - std::abs(center.x)) / (0.28f * OrbitHalfWidth));
        if (EnableTitleMist) DrawMist(center, zodiac, fade);

        // 座標を整数に丸めず、星座全体に同じ移動行列を使う。
        const auto origin = Math::Matrix::CreateTranslation(center.x, center.y, 0);
        const auto& image = m_capricornConstellation.GetInfo();
        if (zodiac == 9 && image.Width && image.Height)
        {
            // 山羊座のシルエットだけを明滅させ、星と線は手前に描く。
            const auto& spirit = m_capricornSpirit.GetInfo();
            if (spirit.Width && spirit.Height && m_capricornSpirit.GetSRView())
            {
                const float pulse = 0.5f + 0.5f * std::cos(DirectX::XM_2PI * m_spiritTime / 3.2f);
                const Math::Color tint(0.73f,0.93f,1.0f,(0.16f + 0.62f * pulse) * fade);
                const float width = 206.0f;
                const float height = width * spirit.Height / spirit.Width;
                sprite.SetMatrix(Math::Matrix::CreateScale(width,height,1) * origin);
                sprite.DrawTex(&m_capricornSpirit,0,0,1,1,nullptr,&tint);
            }
            // 星図の尾と角をシルエットに合わせる。
            const float scale = 0.146f;
            const Math::Color color(1,1,1,fade);
            sprite.SetMatrix(Math::Matrix::CreateScale(image.Width*scale,image.Height*scale,1)
                * Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(-42.0f))
                * Math::Matrix::CreateTranslation(-9.0f,15.0f,0) * origin);
            sprite.DrawTex(&m_capricornConstellation,0,0,1,1,nullptr,&color);
            continue;
        }
        const auto& figure = figures[zodiac];
        const Math::Color line(0.85f,0.94f,1,fade);
        const Math::Color glow(0.70f,0.80f,1,0.85f*fade);
        const Math::Color star(1,0.98f,0.85f,fade);
        for (const auto& edge : figure.lines)
        {
            const auto a = figure.stars[edge.first] * ConstellationScale;
            const auto b = figure.stars[edge.second] * ConstellationScale;
            const auto delta = b-a;
            const auto mid = (a+b)*0.5f;
            sprite.SetMatrix(Math::Matrix::CreateScale(delta.Length(),3.6f,1)
                * Math::Matrix::CreateRotationZ(std::atan2(delta.y,delta.x))
                * Math::Matrix::CreateTranslation(mid.x,mid.y,0) * origin);
            sprite.DrawTex(&m_softLine,0,0,1,1,nullptr,&line);
        }
        for (const auto& point : figure.stars)
        {
            sprite.SetMatrix(Math::Matrix::CreateTranslation(point.x*ConstellationScale,
                point.y*ConstellationScale,0) * origin);
            if (m_starGlow.GetSRView()) sprite.DrawTex(&m_starGlow,0,0,22,22,nullptr,&glow);
            sprite.DrawCircle(0,0,3,&star);
        }
    }
    sprite.SetMatrix(Math::Matrix::Identity);
    context->PSSetSamplers(0, 1, previous.GetAddressOf());
}

void TitleUI::Draw() const
{
    if(!m_visible)return;auto& sprite=SHADER.m_spriteShader;sprite.SetMatrix(Math::Matrix::Identity);
    const auto& info=m_background.GetInfo();
    if(info.Width>0 && info.Height>0)
    {
        const Math::Rectangle source(0,0,info.Width,info.Height);const Math::Color white(1,1,1,1);
        sprite.DrawTex(&m_background,0,0,static_cast<int>(SCREEN_WIDTH),static_cast<int>(SCREEN_HEIGHT),&source,&white,{0.5f,0.5f});
    }
    DrawConstellations();
    const Math::Color footer(0.025f,0.035f,0.055f,0.48f);sprite.DrawBox(0,-326,640,34,&footer);
    for(int i=0;i<3;++i)
    {
        const bool selected=m_selected==i&&!m_settingsOpen,pressed=m_pressed==i;
        if (selected)
        {
            const int x = static_cast<int>(ButtonX[i]);
            const Math::Color highlight(0.20f,0.35f,0.43f,pressed?0.6f:0.25f);
            sprite.DrawBox(x,static_cast<int>(ButtonY),126,23,&highlight);
            DrawUnderline(x,-345,MenuWords[i].width/10);
        }
    }
    if(m_settingsOpen)DrawSettings(false);
    // 生成画像の各単語の中心をボタンの中心に合わせる。
    auto* context = D3D.GetDevContext();
    Microsoft::WRL::ComPtr<ID3D11SamplerState> previous;
    context->PSGetSamplers(0,1,previous.GetAddressOf());
    if (m_linearSampler) context->PSSetSamplers(0,1,m_linearSampler.GetAddressOf());
    for (int i=0; i<3; ++i)
    {
        const bool selected = m_selected==i && !m_settingsOpen;
        const float alpha = m_settingsOpen ? 0.3f : 1.0f;
        const Math::Color color = !Enabled(i) ? Math::Color(0.40f,0.45f,0.51f,alpha)
            : selected ? Math::Color(1,0.97f,0.79f,alpha) : Math::Color(0.86f,0.90f,0.95f,alpha);
        const int y = static_cast<int>(ButtonY) - (m_pressed==i ? 2 : 0);
        if (m_menuLabels.GetSRView())
            sprite.DrawTex(&m_menuLabels,static_cast<int>(ButtonX[i]),y,MenuWords[i].width/5,32,&MenuWords[i],&color);
        else
            sprite.DrawStringCentered(ButtonX[i],static_cast<float>(y+12),Labels[i],
                Math::Vector4(color.x,color.y,color.z,color.w));
    }
    if (m_settingsOpen) DrawSettings(true);
    context->PSSetSamplers(0,1,previous.GetAddressOf());
    if(m_messageTime>0)sprite.DrawStringCentered(0,-279,m_message.c_str(),Math::Vector4(1,0.85f,0.65f,1));
    sprite.SetMatrix(Math::Matrix::Identity);
}

void TitleUI::DrawSettings(bool textOnly) const
{
    auto& sprite=SHADER.m_spriteShader;const Math::Color dim(0,0.02f,0.06f,0.65f),panel(0.035f,0.09f,0.15f,0.97f),border(0.62f,0.74f,0.76f,1),track(0.16f,0.26f,0.34f,1),fill(0.82f,0.86f,0.65f,1);
    if(!textOnly){sprite.DrawBox(0,0,640,360,&dim);sprite.DrawBox(0,-10,290,190,&panel);sprite.DrawBox(0,-10,290,190,&border,false);}
    const bool useAtlas = m_menuLabels.GetSRView() && m_settingLabels.GetSRView();
    const Math::Color gold(1,0.97f,0.79f,1), normal(0.86f,0.90f,0.95f,1);
    if (textOnly && useAtlas)
    {
        sprite.DrawTex(&m_menuLabels,0,119,196,28,&MenuWords[2],&gold);
        const Math::Rectangle back(310,336,640,140), enterKey(584,556,600,140);
        const Math::Color muted(0.56f,0.67f,0.76f,1);
        sprite.DrawTex(&m_settingLabels,0,-115,110,24,&back,m_backHovered?&gold:&normal);
        sprite.DrawTex(&m_settingLabels,0,-166,78,18,&enterKey,&muted);
    }
    else if (textOnly) sprite.DrawStringCentered(0,135,"SETTING",Math::Vector4(1,0.97f,0.78f,1));
    if (!textOnly && m_backHovered) DrawUnderline(0,-135,55);
    const auto& data=m_progress->GetData();
    for(int row=0;row<2;++row)
    {
        const int y=45-row*78;const float volume=row==0?data.bgmVolume:data.seVolume;
        const bool active = !m_backHovered && m_settingRow==row;
        if(!textOnly)
        {
            sprite.DrawBox(40,y,130,3,&track);const int width=static_cast<int>(260*volume);if(width>0)sprite.DrawBox(-90+width/2,y,width/2,3,&fill);
            sprite.DrawCircle(static_cast<int>(-90+260*volume),y,active?8:6,&fill);
            if (active) DrawUnderline(-194,y-20,row==0?42:23);
        }
        else if (useAtlas)
        {
            static const Math::Rectangle labels[] = {{132,96,448,140},{868,96,252,140}};
            const auto* color = active ? &gold : &normal;
            sprite.DrawTex(&m_settingLabels,-194,y,row==0?84:47,26,&labels[row],color);
            // 数字を等間隔に並べ、音量を変えても % の位置を固定する。
            static const Math::Rectangle digits[] = {
                {205,779,110,150},{390,779,110,150},{570,779,110,150},{752,779,110,150},{935,779,110,150},
                {100,1017,110,150},{285,1017,110,150},{475,1017,110,150},{653,1017,110,150},{837,1017,110,150}
            };
            const Math::Rectangle percent(1007,1017,150,150);
            sprite.DrawTex(&m_settingLabels,250,y,22,22,&percent,color);
            int value = static_cast<int>(std::lround(Clip(volume)*100));
            int x = 230;
            do
            {
                sprite.DrawTex(&m_settingLabels,x,y,16,22,&digits[value%10],color);
                x -= 16;
                value /= 10;
            } while (value>0);
        }
        else
        {
            sprite.DrawString(-240,y+12,row==0?"BGM":"SE",Math::Vector4(0.89f,0.92f,0.87f,1));
            const auto percent=std::to_string(static_cast<int>(std::lround(volume*100)))+"%";sprite.DrawString(205,y+12,percent.c_str(),Math::Vector4(0.9f,0.94f,0.85f,1));
        }
    }
    if(textOnly && !useAtlas){sprite.DrawStringCentered(0,-95,"BACK",Math::Vector4(1,0.97f,0.78f,1));sprite.DrawStringCentered(0,-145,"ENTER",Math::Vector4(0.48f,0.61f,0.67f,1));}
}
