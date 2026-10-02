
#ifndef DTP_VERSION_H
#define DTP_VERSION_H

// must equal the version in the plugin-api Q_DECLARE_INTERFACE IIDs: the host matches
// KeyInterface against them exactly, so "0.9.0" would never match "0.9"
#define DTP_PLUGIN_VERSION "0.9.0"

#define DTP_PLUGIN_INTERFACE(x) x "/" DTP_PLUGIN_VERSION

#define


#endif  // DTP_VERSION_H
