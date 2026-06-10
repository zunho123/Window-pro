#include "pch.h"
#include "Core/Event/EventDataImpl/SoundEventData.h"
#include "Resource/ResourceStorage.h"
#include "Sound/Sound.h"

Sound::~Sound()
{
    if (_system)
    {
        _system->close();
        _system->release();
        _system = nullptr;
    }
}
void Sound::Init(const ResourceStorage* storage)
{
    if (!storage)
    {
        return;
    }
    _storage = storage;

    FMOD_RESULT result = FMOD::System_Create(&_system);
    if (result != FMOD_OK || !_system)
    {
        _system = nullptr;
        return;
    }

    result = _system->init(32, FMOD_INIT_NORMAL, nullptr);
    if (result != FMOD_OK)
    {
        _system->release();
        _system = nullptr;
        return;
    }
}

void Sound::Update()
{
    if (_system)
    {
        _system->update();
    }
}

void Sound::OnEvent(Event& event)
{
    auto action = event.action();
    switch (event.code())
    {
    case EventCode::Sound:
    {
        if (action == EventAction::Request)
        {
            auto* soundRequest = event.FetchDesiredData<SoundEventData,
                EventData::SoundEffectRequest>();
            if (!soundRequest)
            {
                return;
            }
            auto* payload = _storage->FindPayload(soundRequest->sound);
            if (!payload)
                return;

            auto* sound = std::get_if<Resource::Sound>(payload);
            FMOD::Channel* channel{};
            _system->playSound(sound->sound, nullptr, false, &channel);

        }
        break;
    }
    case EventCode::Music:
    {
        break;
    }
    }
}
