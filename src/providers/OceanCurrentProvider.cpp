#include "OceanCurrentProvider.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcessEnvironment>
#include <QTextStream>
OceanCurrentProvider::OceanCurrentProvider(QNetworkAccessManager *m,QObject *p):AbstractGribProvider(m,p),workDir(nullptr),process(nullptr){}
OceanCurrentProvider::~OceanCurrentProvider(){if(process&&process->state()!=QProcess::NotRunning)process->kill();delete process;delete workDir;}
bool OceanCurrentProvider::handles(const QString &m,bool e){return e&&(m=="HYCOM"||m=="RTOFS");}
void OceanCurrentProvider::startDownload(const GribRequestParams &p){
 if(workDir){delete workDir;workDir=nullptr;}
 workDir=new QTemporaryDir(QDir::tempPath()+"/xygrib-ocean-XXXXXX");
 if(!workDir->isValid()){emit signalGribLoadError(tr("Cannot create temporary ocean-current workspace."));return;}
 const QString home=workDir->path()+"/home",out=workDir->path()+"/output";
 if(!QDir().mkpath(home)||!QDir().mkpath(out)){emit signalGribLoadError(tr("Cannot create ocean-current workspace directories."));return;}
 QFile resource(":/scripts/grib_downloader.sh");
 if(!resource.open(QIODevice::ReadOnly)){emit signalGribLoadError(tr("Bundled ocean-current downloader is missing."));return;}
 const QString scriptPath=workDir->path()+"/grib_downloader.sh";
 QFile script(scriptPath);
 if(!script.open(QIODevice::WriteOnly)||script.write(resource.readAll())<=0){emit signalGribLoadError(tr("Cannot prepare ocean-current downloader."));return;}
 script.close();
 const bool hycom=p.oceanModel=="HYCOM";
 outputFile=out+(hycom?"/HYCOM_Currents_XyGrib.grb":"/RTOFS_Currents_XyGrib.grb");
 QFile config(home+"/.grib_downloader.conf");
 if(!config.open(QIODevice::WriteOnly|QIODevice::Text)){emit signalGribLoadError(tr("Cannot create ocean-current settings."));return;}
 QTextStream c(&config);
 c<<"LEFT_LON="<<QString::number(p.x0,'f',5)<<"\nRIGHT_LON="<<QString::number(p.x1,'f',5)
  <<"\nTOP_LAT="<<QString::number(p.y1,'f',5)<<"\nBOTTOM_LAT="<<QString::number(p.y0,'f',5)
  <<"\nMODEL="<<(hycom?"hycom":"rtofs")<<"\nVAR_CURRENTS=y\nVAR_SEATEMP=n"
  <<"\nVAR_PRECIP=n\nVAR_WIND=n\nVAR_WAVES=n\nVAR_SWELL=n\nVAR_GUST=n\nVAR_TEMP=n"
  <<"\nVAR_CAPE=n\nVAR_CLOUD=n\nVAR_HUMIDITY=n\nHYCOM_DAYS="<<qBound(1,p.days,8)
  <<"\nOUTPUT_DIR="<<out<<"\nPARALLEL=1\nSATELLITE=y\nCOMPRESS=n\nRESUME=n\nAUTO_CLEAN=n\n";
 config.close();
 if(process){process->deleteLater();process=nullptr;}
 process=new QProcess(this);
 QProcessEnvironment env=QProcessEnvironment::systemEnvironment();env.insert("HOME",home);process->setProcessEnvironment(env);
 process->setProgram("bash");process->setArguments({scriptPath,"--download"});
 connect(process,&QProcess::readyReadStandardOutput,this,[this](){const QString s=QString::fromLocal8Bit(process->readAllStandardOutput()).trimmed();for(const QString &line:s.split('\n',Qt::SkipEmptyParts))emit signalGribSendMessage(line.trimmed());});
 connect(process,&QProcess::readyReadStandardError,this,[this](){const QString s=QString::fromLocal8Bit(process->readAllStandardError()).trimmed();if(!s.isEmpty())emit signalGribSendMessage(s);});
 connect(process,qOverload<int,QProcess::ExitStatus>(&QProcess::finished),this,&OceanCurrentProvider::finishProcess);
 connect(process,&QProcess::errorOccurred,this,[this](QProcess::ProcessError e){if(e==QProcess::FailedToStart)emit signalGribLoadError(tr("Could not start downloader: %1").arg(process->errorString()));});
 isAborted=false;emit signalGribStartLoadData();emit signalGribSendMessage(tr("Downloading %1 surface currents...").arg(p.oceanModel));process->start();
}
void OceanCurrentProvider::finishProcess(int code,QProcess::ExitStatus status){
 if(isAborted)return;
 if(status!=QProcess::NormalExit||code!=0){emit signalGribLoadError(tr("Ocean-current download failed (exit %1). Required tools: curl, CDO, ecCodes, Python xarray and netCDF4.").arg(code));return;}
 QFile f(outputFile);if(!f.open(QIODevice::ReadOnly)){emit signalGribLoadError(tr("Downloader did not produce %1.").arg(QFileInfo(outputFile).fileName()));return;}
 gribData=f.readAll();if(gribData.isEmpty()||!gribData.startsWith("GRIB")){emit signalGribLoadError(tr("Ocean-current GRIB1 output is empty or invalid."));return;}
 emit signalGribSendMessage(tr("Ocean-current GRIB1 ready (%1 KB).").arg(gribData.size()/1024));emit signalGribDataReceived(&gribData,QFileInfo(outputFile).fileName());
}
void OceanCurrentProvider::stop(){isAborted=true;if(process&&process->state()!=QProcess::NotRunning)process->terminate();}
void OceanCurrentProvider::abort(){isAborted=true;if(process&&process->state()!=QProcess::NotRunning)process->kill();}
