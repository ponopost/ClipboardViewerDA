/* daCV.c */
#include <Pilot.h>
/* #include "callback.h" */
#include "res.h"

/* prototype */
void start();
static void event_loop();
static Boolean handle_event( EventPtr event );
static void CbTextScroll( DirectionType updown );
static VoidPtr GetObjectPtr( Int objectID );

/* da main */
void start()
{
	FormPtr form;
	VoidPtr pCbID;
	FieldAttrType fat;
	RectangleType rect;
	Word wScrollPos, wTextHeight, wFieldHeight;
	Word wHeight;

	form = FrmInitForm( DA_FORM_ID );
	FrmSetActiveForm( form );

	pCbID = GetObjectPtr( CB_FILED_ID );
	if( pCbID != NULL ){
		FldGetAttributes( pCbID, &fat );
		fat.editable = true;
		FldSetAttributes( pCbID, &fat );
		FldPaste( pCbID );
		fat.editable = false;
		FldSetAttributes( pCbID, &fat );
		FldGetScrollValues( pCbID, &wScrollPos, &wTextHeight, &wFieldHeight );
		wHeight = wTextHeight * 11;
		if( wHeight >= 11 ){
			wHeight -= 11;
		}
		if( wHeight > 44 ){
			wHeight = 44;
		}
		form->window.windowBounds.topLeft.y -= wHeight;
		form->window.windowBounds.extent.y  += wHeight;
		form->window.clippingBounds.bottom  += wHeight;
		FldGetBounds( pCbID, &rect );
		rect.extent.y += wHeight;
		FldSetBounds( pCbID, &rect );
		FldSetScrollPosition( pCbID, 0 );
	}

	FrmDrawForm( form );

	event_loop();

	FrmEraseForm( form );
	FrmDeleteForm( form );
}

/* event loop */
static void event_loop()
{
	EventType event;
	Word error;
	Boolean done = false;

	do {
		EvtGetEvent( &event, evtWaitForever );
		if( SysHandleEvent( &event ) == false ){
			if( MenuHandleEvent( NULL, &event, &error ) == false ){
				if( FrmHandleEvent( FrmGetActiveForm(), &event ) == false ){
					done = handle_event( &event );
				}
			}
		}
	} while( done == false );
}

/* event handlers */
static Boolean handle_event( EventPtr event )
{
//	RectangleType rect;
	Boolean done = false;

	switch( event->eType ){
	case appStopEvent:
		EvtAddEventToQueue( event );
		done = true;
		break;
	case penDownEvent:
		if( event->screenY < 0 ){
			done = true;
		} else {
		//	FrmGetFormBounds( FrmGetActiveForm(), &rect );
		//	{
			//	char szBuf[32];
			//	StrPrintF( szBuf, "%d.%d - %d.%d, %d", rect.topLeft.x, rect.topLeft.y, rect.extent.x, rect.extent.y, event->screenY );
			//	WinDrawChars( szBuf, StrLen(szBuf), 0, 0 );
		//	}
		//	if(( event->screenY / ( rect.extent.y / 2 )) == 0 ){
		//		CbTextScroll( up );
		//	} else {
		//		CbTextScroll( down );
		//	}
		//	{
		//		char szBuf[8];
		//		StrPrintF( szBuf, "%d", event->screenY );
		//		WinDrawChars( szBuf, StrLen(szBuf), 0, 0 );
		//	}
			if(( event->screenY / ( 14 + 30 )) == 0 ){
				CbTextScroll( up );
			} else {
				CbTextScroll( down );
			}
		}
		break;
	case keyDownEvent:
		switch( event->data.keyDown.chr ){
		case pageUpChr:
			CbTextScroll( up );
			break;
		case pageDownChr:
			CbTextScroll( down );
			break;
	//	case backspaceChr:
	//		ClipboardAddItem( clipboardText, (VoidPtr)0, 0 );
	//		done = true;
	//		break;
		}
		break;
	default:
		break;
	}

	return( done );
}

/* */
static void CbTextScroll( DirectionType updown )
{
	VoidPtr ptr = GetObjectPtr( CB_FILED_ID );
	if( FldScrollable( ptr, updown )){
		FldScrollField( ptr, FldGetVisibleLines( ptr ) - 1, updown );
	}
}

/* */
static VoidPtr GetObjectPtr( Int id )
{
	FormPtr frm = FrmGetActiveForm();
	return( FrmGetObjectPtr( frm, FrmGetObjectIndex( frm, id )));
}

/* eof */
