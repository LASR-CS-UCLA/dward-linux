/* System includes */
#include <stdio.h>

/* Our includes */
#include "Animation.h"
#include "Common.h"
#include "NetworkUtil.h"


/* Forward/external declarations: */
int GetJavaHandles(JNIEnv *, jobject);
void PassSimDataToJava(jstring, JNIEnv*);

/* ... and some globals */
static int gPort;
static JNIEnv *gJavaEnv = NULL;
static jclass gJavaClass = 0;
static jobject gJavaObj, gobj;
static jmethodID gJavaCallbackMethodID;

/*
 * Initializes string with victim addresses
 */
JNIEXPORT jint JNICALL Java_Animation_NativeInitialize  (JNIEnv *env, jobject obj, jint serverPort, jobjectArray array)
{
  const char *str = (*env)->GetStringUTFChars(env, array, 0);
  gPort = (int) serverPort;
  InitializeStrings((char*)str);
  ConnectToServer();
  (*env)->ReleaseStringUTFChars(env, array, str);
  return 0;
}

/* Get handles used to communicate with Java application */
JNIEXPORT void JNICALL Java_Animation_NativePass (JNIEnv *env, jobject obj, jstring mes)
{
  int s;
  GetJavaHandles(env, obj);
  s = getSocketID();
  PassSimDataToJava(mes,env);
}

/* END OF Native Java fuctions definitions, time for some pure C... */

int GetJavaHandles(JNIEnv *env, jobject obj)
{
    jclass clsTmp;
    if (gJavaEnv == NULL)
	{
	    gJavaEnv = env;
	    gJavaObj = obj;
	}	

    /* Get necessary handles for the Java Callback functions (so that we can
     * invoke a Java method in this C file.  (V)V is the
     * (argument-types)return-type signature for the Java method.  V = void */
    clsTmp = (*env)->GetObjectClass(env, obj);
    gJavaClass = (*env)->NewGlobalRef(env, clsTmp);
    gJavaCallbackMethodID=(*env)->GetMethodID(env, clsTmp, "UpdateColors", "(Ljava/lang/String;)V");
    if (gJavaCallbackMethodID==0)
	fprintf(stderr,"Can not locate appropriate method");
    obj=(*env)->AllocObject(env,gJavaClass);
    gobj=obj;
    return 1;
}

/* Communicate data to JAva application */
void PassSimDataToJava(jstring mes, JNIEnv *env)
{
  (*env)->CallVoidMethod(env, gobj, gJavaCallbackMethodID, mes);
}

/* Read data from C application */
JNIEXPORT void JNICALL Java_Animation_NativeReadTimeUpdate
(JNIEnv *env, jobject obj)
{
  char buf[10000];
  GetJavaHandles(env, obj);
  GetMessage(buf);
  PassSimDataToJava((*env)->NewStringUTF(env, buf) ,env);
}















