#include "Config.h"

#include <core-lib/CoreConfig.h>
#include <core-lib/Profiler.h>
#include <core-lib/TestRunner.h>

Config::Config() {
    this->load_settings();
}

void Config::load_settings() {
    auto config = CoreConfig::createConfigSettings();

    config->beginGroup("log");
    if (config->contains("FILE"))
        FILE = config->value("FILE", "log").toString().toUtf8().constData();
    if (config->contains("LOG"))
        LOG = config->value("LOG", true).toBool();
    if (config->contains("LOG_DATE"))
        LOG_DATE = config->value("LOG_DATE", true).toBool();
    if (config->contains(QString("LOG_KEEP_DAYS")))
        LOG_KEEP_DAYS = config->value(QString("LOG_KEEP_DAYS"), 30).toInt();
    if (config->contains("LOG_LEVEL"))
        str_LOG_LEVEL = config->value("LOG_LEVEL", "DEBUG").toString().toUtf8().constData();
    if (config->contains("LOG_TO_FILE"))
        LOG_TO_FILE = config->value("LOG_TO_FILE", true).toBool();
    if (config->contains("PROFILER"))
        PROFILER = config->value("PROFILER", false).toBool();
    if (config->contains("UNITTEST"))
        UNITTEST = config->value("UNITTEST", false).toBool();
    config->endGroup();

    config->beginGroup("modbus");
    if (config->contains(QString("MODBUS_POLL_TIMER")))
        MODBUS_SETTINGS.MODBUS_POLL_TIMER = config->value("MODBUS_POLL_TIMER", 1000).toInt();
    if (config->contains(QString("MODBUS_ADDRESS")))
        MODBUS_SETTINGS.MODBUS_ADDRESS = config->value("MODBUS_ADDRESS", 1).toInt();
    if (config->contains(QString("MODBUS_TYPE")))
        MODBUS_SETTINGS.MODBUS_TYPE = config->value("MODBUS_TYPE", "TCP").toString();
    if (config->contains(QString("MODBUS_IP")))
        MODBUS_SETTINGS.MODBUS_IP = config->value("MODBUS_IP", "192.168.1.5").toString();
    if (config->contains(QString("MODBUS_PORT")))
        MODBUS_SETTINGS.MODBUS_PORT = config->value("MODBUS_PORT", 502).toInt();
    if (config->contains(QString("MODBUS_SERIAL_PORT")))
        MODBUS_SETTINGS.MODBUS_SERIAL_PORT = config->value("MODBUS_SERIAL_PORT", "COM1").toString();
    if (config->contains(QString("MODBUS_BAUDRATE")))
        MODBUS_SETTINGS.MODBUS_BAUDRATE = config->value("MODBUS_BAUDRATE", 115200).toInt();
    if (config->contains(QString("MODBUS_DATA_BITS")))
        MODBUS_SETTINGS.MODBUS_DATA_BITS = config->value("MODBUS_DATA_BITS", 8).toInt();
    if (config->contains(QString("MODBUS_STOP_BITS")))
        MODBUS_SETTINGS.MODBUS_STOP_BITS = config->value("MODBUS_STOP_BITS", 1).toInt();
    if (config->contains(QString("MODBUS_PARITY")))
        MODBUS_SETTINGS.MODBUS_PARITY = config->value("MODBUS_PARITY", "NoParity").toString();
    if (config->contains(QString("MODBUS_FORMAT")))
        MODBUS_SETTINGS.MODBUS_FORMAT = config->value("MODBUS_FORMAT", "ABCD").toString();
    config->endGroup();

    config->beginGroup("system");
    if (config->contains("APPLICATION_NAME"))
        APPLICATION_NAME = config->value("APPLICATION_NAME", "modbus-client").toString().toUtf8().constData();
    if (config->contains("ORGANIZATION_NAME"))
        ORGANIZATION_NAME = config->value("ORGANIZATION_NAME", "ACS").toString().toUtf8().constData();
    if (config->contains("VERSION"))
        VERSION = config->value("VERSION", "1.0.0").toString().toUtf8().constData();
    config->endGroup();

    LOG_LEVEL = logLevelFromString(str_LOG_LEVEL.c_str());
    applyDerived();
}

bool Config::save_settings() const
{
    auto config = CoreConfig::createConfigSettings();
    config->beginGroup("log");
    config->setValue("FILE", QString::fromStdString(FILE));
    config->setValue("LOG", LOG ? 1 : 0);
    config->setValue("LOG_DATE", LOG_DATE ? 1 : 0);
    config->setValue("LOG_KEEP_DAYS", LOG_KEEP_DAYS);
    config->setValue("LOG_LEVEL", logLevelToString(LOG_LEVEL));
    config->setValue("LOG_TO_FILE", LOG_TO_FILE ? 1 : 0);
    config->setValue("PROFILER", PROFILER ? 1 : 0);
    config->setValue("UNITTEST", UNITTEST ? 1 : 0);
    config->endGroup();

    config->beginGroup("modbus");
    config->setValue("MODBUS_ENABLE", MODBUS_SETTINGS.MODBUS_ENABLE);
    config->setValue("MODBUS_POLL_TIMER", MODBUS_SETTINGS.MODBUS_POLL_TIMER);
    config->setValue("MODBUS_ADDRESS", MODBUS_SETTINGS.MODBUS_ADDRESS);
    config->setValue("MODBUS_TYPE", MODBUS_SETTINGS.MODBUS_TYPE);
    config->setValue("MODBUS_IP", MODBUS_SETTINGS.MODBUS_IP);
    config->setValue("MODBUS_PORT", MODBUS_SETTINGS.MODBUS_PORT);
    config->setValue("MODBUS_SERIAL_PORT", MODBUS_SETTINGS.MODBUS_SERIAL_PORT);
    config->setValue("MODBUS_BAUDRATE", MODBUS_SETTINGS.MODBUS_BAUDRATE);
    config->setValue("MODBUS_DATA_BITS", MODBUS_SETTINGS.MODBUS_DATA_BITS);
    config->setValue("MODBUS_STOP_BITS", MODBUS_SETTINGS.MODBUS_STOP_BITS);
    config->setValue("MODBUS_PARITY", MODBUS_SETTINGS.MODBUS_PARITY);
    config->setValue("MODBUS_FORMAT", MODBUS_SETTINGS.MODBUS_FORMAT);
    config->endGroup();
    config->sync();

    config->beginGroup("system");
    config->setValue("APPLICATION_NAME", APPLICATION_NAME);
    config->setValue("ORGANIZATION_NAME", ORGANIZATION_NAME);
    config->setValue("VERSION", VERSION);
    config->endGroup();

    config->sync();
    return config->status() == QSettings::NoError;
}

void Config::applyDerived() {
    Logger::__log_enable = LOG;
    Logger::__log_to_file = LOG_TO_FILE;
    Logger::__log_date = LOG_DATE;
    Logger::__log_file = FILE;
    Logger::__log_keep_days = LOG_KEEP_DAYS;
    Logger::__log_level = static_cast<LOG_LEV>(LOG_LEVEL);

    Logger::log_init();

    Profiler::_enable = PROFILER;
    TestRunner::_enable = UNITTEST;
}
