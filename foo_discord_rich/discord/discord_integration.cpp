#include <stdafx.h>

#include "discord_integration.h"

#include <fb2k/config.h>

namespace drp
{

DiscordAdapter& DiscordAdapter::GetInstance()
{
    static DiscordAdapter discordHandler;
    return discordHandler;
}

void DiscordAdapter::Initialize()
{
    // migrate old settings
    if ( config::bottomTextQuery_v1_deprecated.GetValue() != config::bottomTextQuery_v1_deprecated.GetDefaultValue() )
    {
        config::bottomTextQuery = config::bottomTextQuery_v1_deprecated.GetValue();
        config::middleTextQuery = "";
        config::bottomTextQuery_v1_deprecated = config::bottomTextQuery_v1_deprecated.GetDefaultValue();
    }
    if ( !config::textDefaultsMigrated_v2 )
    {
        if ( config::topTextQuery.GetValue() == "[%title%]" )
        {
            config::topTextQuery = "[%artist% - ]%title%";
        }
        if ( config::middleTextQuery.GetValue() == "[by %album artist%]" )
        {
            config::middleTextQuery = "[%album%]";
        }
        config::textDefaultsMigrated_v2 = true;
    }
    if ( !config::textDefaultsMigrated_v3 )
    {
        if ( config::middleTextQuery.GetValue() == "[%album%]" )
        {
            config::middleTextQuery = "";
        }
        config::textDefaultsMigrated_v3 = true;
    }

    appToken_ = config::discordAppToken;

    Connect();

    hasPresence_ = true; ///< Discord may use default app handler, which we need to override

    auto pm = GetPresenceModifier();
    pm.UpdateImage();
    pm.Disable(); ///< we don't want to activate presence yet
}

void DiscordAdapter::Finalize()
{
    Disconnect();
}

void DiscordAdapter::OnSettingsChanged()
{
    if ( appToken_ != static_cast<std::string>( config::discordAppToken ) )
    {
        Finalize();
        Initialize();
    }

    auto pm = GetPresenceModifier();
    pm.UpdateImage();
    pm.UpdateSmallImage();
    pm.UpdateTrack();
    if ( !config::isEnabled )
    {
        pm.Disable();
    }
}

bool DiscordAdapter::HasPresence() const
{
    return hasPresence_;
}

void DiscordAdapter::SendPresence()
{
    if ( config::isEnabled )
    {
        Connect();
        Discord_UpdatePresence( &presenceData_.presence );
        hasPresence_ = true;
    }
    else
    {
        Disconnect();
    }

    if ( isConnected_ )
    {
        Discord_RunCallbacks();
    }
}

void DiscordAdapter::ClearPresence()
{
    Disconnect();
}

void DiscordAdapter::Connect()
{
    if ( isConnected_ )
    {
        return;
    }

    DiscordEventHandlers handlers{};

    handlers.ready = OnReady;
    handlers.disconnected = OnDisconnected;
    handlers.errored = OnErrored;

    Discord_Initialize( appToken_.c_str(), &handlers, 1, nullptr );
    Discord_RunCallbacks();
    isConnected_ = true;
}

void DiscordAdapter::Disconnect()
{
    if ( !isConnected_ )
    {
        return;
    }

    Discord_Shutdown(); ///< closing the connection removes the activity from Discord
    isConnected_ = false;
    hasPresence_ = false;
}

PresenceModifier DiscordAdapter::GetPresenceModifier()
{
    return PresenceModifier( *this, presenceData_ );
}

void DiscordAdapter::OnReady( const DiscordUser* request )
{
    FB2K_console_formatter() << DRP_NAME_WITH_VERSION << ": connected to " << ( request->username ? request->username : "<null>" );
}

void DiscordAdapter::OnDisconnected( int errorCode, const char* message )
{
    FB2K_console_formatter() << DRP_NAME_WITH_VERSION << ": disconnected with code " << errorCode;
    if ( message )
    {
        FB2K_console_formatter() << message;
    }
}

void DiscordAdapter::OnErrored( int errorCode, const char* message )
{
    FB2K_console_formatter() << DRP_NAME_WITH_VERSION << ": error " << errorCode;
    if ( message )
    {
        FB2K_console_formatter() << message;
    }
}

} // namespace drp
