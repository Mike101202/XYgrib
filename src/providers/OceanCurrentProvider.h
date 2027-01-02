#ifndef OCEAN_CURRENT_PROVIDER_H
#define OCEAN_CURRENT_PROVIDER_H
#include "AbstractGribProvider.h"
#include <QProcess>
#include <QTemporaryDir>
class OceanCurrentProvider : public AbstractGribProvider {
 Q_OBJECT
public:
 explicit OceanCurrentProvider(QNetworkAccessManager *manager, QObject *parent=nullptr);
 ~OceanCurrentProvider() override;
 static bool handles(const QString &model, bool enabled);
 void startDownload(const GribRequestParams &params) override;
 void stop() override;
 void abort() override;
private:
 QTemporaryDir *workDir;
 QProcess *process;
 QByteArray gribData;
 QString outputFile;
 void finishProcess(int exitCode, QProcess::ExitStatus status);
};
#endif
