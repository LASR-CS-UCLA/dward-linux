import java.util.*;
import javax.swing.*;
import javax.swing.event.*;
import java.awt.event.*;
import java.awt.*;
import java.awt.geom.*;
import java.io.*;

/* Class that holds the summary for the test */
public class SummaryFrame extends JFrame 
{
    String summary;
    JTextArea ta;
    
    public SummaryFrame() {
    	super("Summary");
    	this.getContentPane().setLayout(new BorderLayout());
	ta = new JTextArea(15,30);
	ta.setFont(new Font("Arial",Font.BOLD,12));
	this.getContentPane().add("Center",ta);
    } 
    
    public void DrawMessage(String message)
    {
	ta.replaceRange(message,0,ta.getText().length());
    }    
} 








