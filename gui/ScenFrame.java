import java.util.*;
import javax.swing.*;
import javax.swing.event.*;
import java.awt.event.*;
import java.awt.*;
import java.awt.geom.*;
import java.io.*;

/* Class that holds the scenario for the test */
public class ScenFrame extends JFrame 
{
    String scenario;
    JTextArea ta;
    
    public ScenFrame() {
    	super("Scenario");
    	this.getContentPane().setLayout(new BorderLayout());
	ta = new JTextArea();
	ta.setFont(new Font("Arial",Font.BOLD,14));
	this.getContentPane().add("Center",ta);
    } 
    
    public void InsertMessage(String message, int time)
    {
	int m = time/60;
	String t = new String();
	if (m<10)
	    t="0";
	t = t+m+":";
	if (time%60<10)
	    t = t + "0";
	t = t+(time%60);
	ta.append(t+" "+message+"\n");
    }    
} 


